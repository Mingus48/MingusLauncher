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
#include <cassert>
#include <stdexcept>
#include "useful.h"
#include "apiChecker.h"

namespace fs = std::filesystem;
using namespace std::chrono;
using namespace std::chrono_literals;
using json = nlohmann::json;
using std::string;
using std::vector;
using std::cout;

/// <summary>
/// needs actuall errors
/// </summary>

json apiChecker::profile;

string apiChecker::getOauthToken(){
	json tokensJson;
	json oauthTokens;
	json oauthResp;
	if(fs::directory_entry(fs::path(homePath.string() + "/tokens.json")).exists()){
		std::ifstream fin(homePath.string() + "/tokens.json");
		tokensJson = json::parse(fin);
		fin.close();
		if(tokensJson.contains("oauth2")){
			oauthTokens = tokensJson["oauth2"];
			time_point<system_clock, seconds> expires;
			std::stringstream ss(oauthTokens["expires"].get<string>());
			ss >> parse("%F %T", expires);
			if(system_clock::now() < expires){
				return oauthTokens["access"];
			}else{
				oauthResp = apiChecker::refreshOauthToken(oauthTokens["refresh"]);
			}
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
	tokensJson["oauth2"] = oauthTokens;
	std::ofstream fout(homePath.string() + "/tokens.json");
	fout << tokensJson.dump(2);
	fout.close();
	return oauthResp["access_token"];
}

json apiChecker::newOauthToken(){
	cpr::Url authUrl = "https://login.microsoftonline.com/consumers/oauth2/v2.0/devicecode";
	cpr::Payload authPayload{{"client_id", "6c36b9e4-afe8-4089-b7b9-1d8fa610b7ba"}, {"scope", "XboxLive.signin offline_access"}};
	cpr::Response r = cpr::Post(authUrl, authPayload);
	json authResp = json::parse(r.text);
	
	cout << authResp["verification_uri"].get<string>() << "\nCode: " << authResp["user_code"].get<string>() << "\n";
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
		if(oauthResp.contains("error")){
			if(oauthResp["error"].get<string>() != "authorization_pending"){
				throw std::runtime_error("Oauth response error " + oauthResp["error"].get<string>() + " is unexpected");
			}
		}else if(oauthResp.contains("access_token")){
			notRecievedToken = false;
		}else{
			throw std::runtime_error("Error: expected access token or error, but got this instead: " + oauthResp.dump(2));
		}
	}
	return oauthResp;
}

json apiChecker::refreshOauthToken(string refreshToken){
	cpr::Url tokenUrl = "https://login.microsoftonline.com/consumers/oauth2/v2.0/token";
	cpr::Payload tokenPayload{{"client_id", "6c36b9e4-afe8-4089-b7b9-1d8fa610b7ba"}, {"scope", "XboxLive.signin offline_access"}, {"refresh_token", refreshToken}, {"grant_type", "refresh_token"}};
	cpr::Response r = cpr::Post(tokenUrl, tokenPayload);
	json oauthResp = json::parse(r.text);
	return oauthResp;
}

string apiChecker::getXboxLiveToken(){
	string oauthAccessToken = getOauthToken();
	json tokensJson;
	json xboxLiveTokens;
	if(fs::directory_entry(fs::path(homePath.string() + "/tokens.json")).exists()){
		std::ifstream fin(homePath.string() + "/tokens.json");
		tokensJson = json::parse(fin);
		fin.close();
		if(tokensJson.contains("xboxLive")){
			xboxLiveTokens = tokensJson["xboxLive"];
			time_point<system_clock, seconds> expires;
			std::stringstream ss(xboxLiveTokens["expires"].get<string>());
			ss >> parse("%F %T", expires);
			if(system_clock::now() < expires){
				return xboxLiveTokens["access"];
			}
		}
	}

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

	xboxLiveTokens["access"] = liveResp["Token"];
	xboxLiveTokens["userHash"] = liveResp["DisplayClaims"]["xui"][0]["uhs"];
	time_point<system_clock, seconds> expireTime;
	std::stringstream ss(liveResp["NotAfter"].get<string>());
	ss >> parse("%FT%T%Z", expireTime);
	ss.str("");
	ss.clear();
	ss << expireTime;
	xboxLiveTokens["expires"] = ss.str();
	tokensJson["xboxLive"] = xboxLiveTokens;
	std::ofstream fout(homePath.string() + "/tokens.json");
	fout << tokensJson.dump(2);
	fout.close();
	return liveResp["Token"];
}

string apiChecker::getXSTSToken(){
	string liveToken = getXboxLiveToken();
	json tokensJson;
	json xstsTokens;
	if(fs::directory_entry(fs::path(homePath.string() + "/tokens.json")).exists()){
		std::ifstream fin(homePath.string() + "/tokens.json");
		tokensJson = json::parse(fin);
		fin.close();
		if(tokensJson.contains("XSTS")){
			xstsTokens = tokensJson["XSTS"];
			time_point<system_clock, seconds> expires;
			std::stringstream ss(xstsTokens["expires"].get<string>());
			ss >> parse("%F %T", expires);
			if(system_clock::now() < expires){
				return xstsTokens["access"];
			}
		}
	}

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

	xstsTokens["access"] = xstsResp["Token"];
	time_point<system_clock, seconds> expireTime;
	std::stringstream ss(xstsResp["NotAfter"].get<string>());
	ss >> parse("%FT%T%Z", expireTime);
	ss.str("");
	ss.clear();
	ss << expireTime;
	xstsTokens["expires"] = ss.str();
	tokensJson["XSTS"] = xstsTokens;
	std::ofstream fout(homePath.string() + "/tokens.json");
	fout << tokensJson.dump(2);
	fout.close();
	return xstsResp["Token"];
}

string apiChecker::getMinecraftToken(){
	string xstsToken = getXSTSToken();
	json tokensJson;
	json mcTokens;
	string userHash;
	if(fs::directory_entry(fs::path(homePath.string() + "/tokens.json")).exists()){
		std::ifstream fin(homePath.string() + "/tokens.json");
		tokensJson = json::parse(fin);
		fin.close();
		if(tokensJson.contains("MC")){
			mcTokens = tokensJson["MC"];
			time_point<system_clock, seconds> expires;
			std::stringstream ss(mcTokens["expires"].get<string>());
			ss >> parse("%F %T", expires);
			if(system_clock::now() < expires){
				return mcTokens["access"];
			}
		}
		assert(tokensJson.contains("xboxLive") && "Tokens json does not contain xboxLive");
		assert(tokensJson["xboxLive"].contains("userHash") && "Tokens json does not contain userHash");
		userHash = tokensJson["xboxLive"]["userHash"];
	}
	assert(userHash != "" && "UserHash is empty");

	cpr::Url url = "https://api.minecraftservices.com/authentication/login_with_xbox";
	cpr::Header head{{"Content-Type", "application/json"}};
	json bodyJSON;
	bodyJSON["identityToken"] = "XBL3.0 x=" + userHash + ";" + xstsToken;
	cpr::Body body = bodyJSON.dump();
	cpr::Response r = cpr::Post(url, head, body);
	json mcResp = json::parse(r.text);

	mcTokens["access"] = mcResp["access_token"];
	time_point<system_clock, seconds> expireTime = floor<seconds>(system_clock::now() + seconds(mcResp["expires_in"].get<int>()));
	std::ostringstream ss;
	ss << expireTime;
	mcTokens["expires"] = ss.str();
	tokensJson["MC"] = mcTokens;
	std::ofstream fout(homePath.string() + "/tokens.json");
	fout << tokensJson.dump(2);
	fout.close();
	return mcResp["access_token"];
}

string apiChecker::getXUID(){
	string liveToken = getXboxLiveToken();
	json tokensJson;
	if(fs::directory_entry(fs::path(homePath.string() + "/tokens.json")).exists()){
		std::ifstream fin(homePath.string() + "/tokens.json");
		tokensJson = json::parse(fin);
		fin.close();
		if(tokensJson.contains("xuid")){
			return tokensJson["xuid"];
		}
	}

	cpr::Url url = "https://xsts.auth.xboxlive.com/xsts/authorize";
	cpr::Header head{{"Content-Type", "application/json"}, {"Accept", "application/json"}};
	json bodyJSON;
	bodyJSON["Properties"]["SandboxId"] = "RETAIL";
	bodyJSON["Properties"]["UserTokens"] = {liveToken};
	bodyJSON["RelyingParty"] = "http://xboxlive.com";
	bodyJSON["TokenType"] = "JWT";
	cpr::Body body = bodyJSON.dump();
	cpr::Response r = cpr::Post(url, head, body);
	json xuidResp = json::parse(r.text);

	tokensJson["xuid"] = xuidResp["DisplayClaims"]["xui"][0]["xid"];
	std::ofstream fout(homePath.string() + "/tokens.json");
	fout << tokensJson.dump(2);
	fout.close();
	return xuidResp["DisplayClaims"]["xui"][0]["xid"];
}

json apiChecker::getProfile(){
	if(!profile.empty()){
		return profile;
	}
	string mcToken = getMinecraftToken();
	cpr::Url url = "https://api.minecraftservices.com/minecraft/profile";
	cpr::Header head{{"Authorization", "Bearer " + mcToken}};
	cpr::Response r = cpr::Get(url, head);
	profile = json::parse(r.text);
	return profile;
}

bool apiChecker::ownsTheGame(){
	string mcToken = getMinecraftToken();
	json playerProfile = getProfile();
	string uuid = playerProfile["id"];
	cpr::Url url = "https://api.minecraftservices.com/entitlements/license";
	cpr::Header head{{"Authorization", "Bearer " + mcToken}};
	cpr::Parameters params{{"requestId", uuid}};
	cpr::Response r = cpr::Get(url, head, params);
	if(!r.text.empty()){
		json resp = json::parse(r.text);
		bool hasProduct = false;
		bool hasGame = false;
		vector<json> items = resp["items"].get<vector<json>>();
		for(json j : items){
			if(j["name"] == "product_minecraft"){
				hasProduct = true;
			}
			if(j["name"] == "game_minecraft"){
				hasGame = true;
			}
		}
		return hasProduct && hasGame;
	}
	return false;
}