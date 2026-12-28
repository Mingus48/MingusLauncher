#include <iostream>
#include <nlohmann/json.hpp>
#include <vector>
#include <string>
#include <filesystem>
#include "useful.h"
#include "apiChecker.h"
#include "javaDictator.h"

namespace fs = std::filesystem;
using json = nlohmann::json;
using std::string;
using std::vector;
using std::cout;

json javaDictator::featureList;
json javaDictator::subList;

void javaDictator::setupFeatureList(json manifest){
	featureList["is_demo_user"] = false;
	featureList["has_custom_resolution"] = false;
	featureList["has_quick_plays_support"] = false;
	featureList["is_quick_play_singleplayer"] = false;
	featureList["is_quick_play_multiplayer"] = false;
	featureList["is_quick_play_realms"] = false;
	cout << "Feature List:\n" << featureList.dump(2) << "\n\n";
}

void javaDictator::setupSubList(json manifest){
	subList["version_name"] = manifest["id"];
	subList["assets_index_name"] = manifest["assetIndex"]["id"];
	subList["version_type"] = manifest["type"];

	subList["game_directory"] = homePath.string();
	subList["assets_root"] = homePath.string() + "/assets";
	subList["natives_directory"] = homePath.string() + "/bin";

	subList["launcher_name"] = "Mingus Launcher";
	subList["launcher_version"] = "unreleased";
	subList["clientid"] = "6c36b9e4 - afe8 - 4089 - b7b9 - 1d8fa610b7ba";

	subList["classpath"] = "";

	string mcToken = apiChecker::getMinecraftToken();
	json profile = apiChecker::getProfile(mcToken);
	subList["auth_player_name"] = profile["name"];
	subList["auth_uuid"] = profile["id"];
	subList["auth_access_token"] = mcToken;
	subList["auth_xuid"] = apiChecker::getXUID();
	cout << "Sub List:\n" << subList.dump(2) << "\n\n";
}

void javaDictator::downloadJRE(json jreManifest){
	fs::current_path(homePath);
	if(!fs::directory_entry("jre").exists()){
		fs::create_directory("jre");
	}
	fs::current_path("jre");
	for(auto j : jreManifest["files"].items()){
		json fileSpecs = j.value();
		string name = j.key();
		if(fileSpecs["type"] == "directory"){
			if(!fs::directory_entry(name).exists()){
				fs::create_directory(name);
			}
		} else if(fileSpecs["type"] == "file"){
			string url = fileSpecs["downloads"]["raw"]["url"];
			string hash = fileSpecs["downloads"]["raw"]["sha1"];
			if(!fs::directory_entry(name).exists()){
				downloadToFile(name, url, hash);
			} else if(hashFile(name) != hash){
				downloadToFile(name, url, hash);
			}
		} else{
			cout << "Unknown file type in JRE\n";
		}
	}
}

vector<string> javaDictator::getArgs(){
	vector<string> args;
	json manifest;
	json argsJson = manifest["arguments"];
	for(auto j : argsJson["default-user-jvm"]){
		bool allow = false;
		if(j.is_string()){
			args.push_back(j.get<string>());
		}else{
			if(j.contains("rules")){
				allow = rulesCheck(j["rules"]);
			}else{
				allow = true;
			}
			if(allow){
				vector<string> values = j["value"];
				for(string str : values){
					args.push_back(str);
				}
			}
		}
	}
	return args;
}

bool javaDictator::rulesCheck(json rules){
	for(json rule : rules){
		if(rule.contains("os")){
			bool allowing = true;
			if(rule["os"].contains("name")){
				allowing = allowing && (rule["os"]["name"] == os::osType);
				if(rule["os"].contains("versionRange")){
					if(rule["os"]["versionRange"].contains("min")){
						allowing = allowing && os::isNewerThan(rule["os"]["versionRange"]["min"]);
					}
					if(rule["os"]["versionRange"].contains("max")){
						allowing = allowing && !os::isNewerThan(rule["os"]["versionRange"]["max"]);
					}
				}
			}
			if(rule["os"].contains("arch")){
				allowing = allowing && (rule["os"]["arch"] == os::archType);
			}
			if(allowing){
				return rule["action"] == "allow";
			}
		}
		if(rule.contains("features")){
			string feat;
			for(auto j : rule["features"].items()){
				feat = j.key();
			}
			if(!featureList.contains(feat)){
				cout << "Feature list does not contain required feature";
				int x = 0;
				int y = 1 / x;
			}
			bool supportsFeature = featureList[feat] == rule["features"]["feat"];
			if(supportsFeature){
				return rule["action"] == "allow";
			}
		}
	}
	return false;
}