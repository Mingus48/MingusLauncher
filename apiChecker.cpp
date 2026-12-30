#include <iostream>
#include <nlohmann/json.hpp>
#include <cpr/cpr.h>
#include <vector>
#include <string>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <thread>
#include <chrono>
#include "useful.h"
#include "apiChecker.h"

namespace fs = std::filesystem;
using json = nlohmann::json;
using std::string;
using std::vector;
using std::cout;

string apiChecker::oauthAccessToken = "";
string apiChecker::oauthRefreshToken = "";
string apiChecker::uHash = "";

/// <summary>
/// needs better way to handle token so multiple same requests are not used
/// </summary>

string apiChecker::getOauthToken(){
	using namespace std::chrono;
	using namespace std::chrono_literals;
	json oauthTokens;
	json oauthResp;
	if(fs::directory_entry(fs::path(homePath.string() + "/tokens.json")).exists()){
		std::ifstream fin(homePath.string() + "/tokens.json");
		oauthTokens = json::parse(fin);
		fin.close();
		time_point<system_clock, seconds> expires;
		std::stringstream ss(oauthTokens["expires"].get<string>());
		ss >> parse("%F %T", expires);
		//cout << "got time\n";
		if(system_clock::now() < expires){
			//cout << "token still usable\n";
			return oauthTokens["access"];
		}else{
			oauthResp = apiChecker::refreshOauthToken(oauthTokens["refresh"]);
		}
	}
	if(oauthResp.empty() || oauthResp.contains("error")){
		oauthResp = newOauthToken();
	}
	oauthTokens["access"] = oauthResp["access_token"];
	oauthTokens["refresh"] = oauthResp["refresh_token"];
	time_point<system_clock, seconds> expireTime = floor<seconds>(system_clock::now() + seconds(oauthResp["expires_in"].get<int>()));
	std::ostringstream ss;
	ss << expireTime;
	oauthTokens["expires"] = ss.str();
	std::ofstream fout(homePath.string() + "/tokens.json");
	fout << oauthTokens.dump(2);
	fout.close();
	return oauthResp["access_token"];
}

json apiChecker::newOauthToken(){
	using namespace std::chrono_literals;
	cpr::Url authUrl = "https://login.microsoftonline.com/consumers/oauth2/v2.0/devicecode";
	cpr::Payload authPayload{{"client_id", "6c36b9e4-afe8-4089-b7b9-1d8fa610b7ba"}, {"scope", "XboxLive.signin offline_access"}};
	cpr::Response r = cpr::Post(authUrl, authPayload);
	json authResp = json::parse(r.text);
	//cout << authResp.dump(2) << "\n";
	//cout << authResp["verification_uri"].get<string>() << "?otc=" << authResp["user_code"].get<string>() << "\n";
	string userCode = authResp["user_code"];
	string deviceCode = authResp["device_code"];
	int interval = authResp["interval"];

	cpr::Url tokenUrl = "https://login.microsoftonline.com/consumers/oauth2/v2.0/token";
	cpr::Payload tokenPayload{{"grant_type", "urn:ietf:params:oauth:grant-type:device_code"} ,{"client_id", "6c36b9e4-afe8-4089-b7b9-1d8fa610b7ba"}, {"device_code", deviceCode}};
	json oauthResp;
	bool notRecievedToken = true;
	while(notRecievedToken){
		std::this_thread::sleep_for(5s);
		cpr::Response r = cpr::Post(tokenUrl, tokenPayload);
		oauthResp = json::parse(r.text);
		//cout << oauthResp.dump(2) << "\n";
		if(oauthResp.contains("error")){
			if(oauthResp["error"].get<string>() != "authorization_pending"){
				//cout << "Error: " << oauthResp["error"] << " is unexpected\n";
				int x = 0;
				int y = 1 / x;
			}
		} else if(oauthResp.contains("access_token")){
			notRecievedToken = false;
		} else{
			//cout << "Error: expected access token or error, but got this instead: " << oauthResp.dump(2) << "\n";
			int x = 0;
			int y = 1 / x;
		}
	}
	return oauthResp;
}

json apiChecker::refreshOauthToken(string refreshToken){
	cpr::Url tokenUrl = "https://login.microsoftonline.com/consumers/oauth2/v2.0/token";
	cpr::Payload tokenPayload{{"client_id", "6c36b9e4-afe8-4089-b7b9-1d8fa610b7ba"}, {"scope", "XboxLive.signin offline_access"}, {"refresh_token", refreshToken}, {"grant_type", "refresh_token"}};
	cpr::Response r = cpr::Post(tokenUrl, tokenPayload);
	json oauthResp = json::parse(r.text);
	//cout << oauthResp.dump(2) << "\n";
	return oauthResp;
}

string apiChecker::getXboxLiveToken(){
	string oauthAccessToken = getOauthToken();
	cpr::Url url = "https://user.auth.xboxlive.com/user/authenticate";
	cpr::Header head{{"Content-Type", "application/json"}, {"Accept", "application/json"}};
	json bodyJSON;
	bodyJSON["Properties"]["AuthMethod"] = "RPS";
	bodyJSON["Properties"]["SiteName"] = "user.auth.xboxlive.com";
	bodyJSON["Properties"]["RpsTicket"] = "d=" + oauthAccessToken;
	bodyJSON["RelyingParty"] = "http://auth.xboxlive.com";
	bodyJSON["TokenType"] = "JWT";
	cpr::Body body = bodyJSON.dump();
	cpr::Response r = cpr::Post(url, head, body);
	json liveResp = json::parse(r.text);
	//cout << json::parse(r.text).dump(2) << "\n";
	uHash = liveResp["DisplayClaims"]["xui"][0]["uhs"];
	return liveResp["Token"];
}

string apiChecker::getXSTSToken(){
	string liveToken = getXboxLiveToken();
	cpr::Url url = "https://xsts.auth.xboxlive.com/xsts/authorize";
	cpr::Header head{{"Content-Type", "application/json"},{"Accept", "application/json"}};
	json bodyJSON;
	bodyJSON["Properties"]["SandboxId"] = "RETAIL";
	bodyJSON["Properties"]["UserTokens"] = {liveToken};
	bodyJSON["RelyingParty"] = "rp://api.minecraftservices.com/";
	bodyJSON["TokenType"] = "JWT";
	cpr::Body body = bodyJSON.dump();
	cpr::Response r = cpr::Post(url, head, body);
	json xstsResp = json::parse(r.text);
	//cout << xstsResp.dump(2) << "\n";
	return xstsResp["Token"];
}

string apiChecker::getMinecraftToken(){
	string xstsToken = getXSTSToken();
	cpr::Url url = "https://api.minecraftservices.com/authentication/login_with_xbox";
	cpr::Header head{{"Content-Type", "application/json"}};
	json bodyJSON;
	bodyJSON["identityToken"] = "XBL3.0 x=" + uHash + ";" + xstsToken;
	cpr::Body body = bodyJSON.dump();
	cpr::Response r = cpr::Post(url, head, body);
	json mcResp = json::parse(r.text);
	//cout << mcResp.dump(2) << "\n";
	return mcResp["access_token"];
}

string apiChecker::getXUID(){
	string liveToken = getXboxLiveToken();
	cpr::Url url = "https://xsts.auth.xboxlive.com/xsts/authorize";
	cpr::Header head{{"Content-Type", "application/json"}, {"Accept", "application/json"}};
	json bodyJSON;
	bodyJSON["Properties"]["SandboxId"] = "RETAIL";
	bodyJSON["Properties"]["UserTokens"] = {liveToken};
	bodyJSON["RelyingParty"] = "http://xboxlive.com";
	bodyJSON["TokenType"] = "JWT";
	cpr::Body body = bodyJSON.dump();
	cpr::Response r = cpr::Post(url, head, body);
	//cout << r.text << "rtext\n";// << r.error << "\n";
	json xuidResp = json::parse(r.text);
	//cout << xuidResp.dump(2) << "\n";
	return xuidResp["DisplayClaims"]["xui"][0]["xid"];
}

json apiChecker::getProfile(string mcToken){
	cpr::Url url = "https://api.minecraftservices.com/minecraft/profile";
	cpr::Header head{{"Authorization", "Bearer " + mcToken}};
	cpr::Response r = cpr::Get(url, head);
	//cout << r.text << " txt\n";
	json profile = json::parse(r.text);
	return profile;
}