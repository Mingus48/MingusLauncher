#include <iostream>
#include <nlohmann/json.hpp>
#include <vector>
#include <string>
#include <filesystem>
#include <fstream>
#include <cassert>
#include <stdexcept>
#include "useful.h"
#include "apiChecker.h"
#include "librarian.h"
#include "javaDictator.h"

namespace fs = std::filesystem;
using json = nlohmann::json;
using std::string;
using std::vector;
using std::cout;

json javaDictator::featureList;
json javaDictator::subList;
vector<string> javaDictator::defaultJvm;
vector<string> javaDictator::game;
vector<string> javaDictator::jvm;

void javaDictator::setupFeatureList(json manifest){
	featureList["is_demo_user"] = false;
	featureList["has_custom_resolution"] = false;
	featureList["has_quick_plays_support"] = false;
	featureList["is_quick_play_singleplayer"] = false;
	featureList["is_quick_play_multiplayer"] = false;
	featureList["is_quick_play_realms"] = false;
}

void javaDictator::setupSubList(json manifest){
	subList["version_name"] = manifest["id"];
	subList["assets_index_name"] = manifest["assetIndex"]["id"];
	subList["version_type"] = manifest["type"];

	subList["game_directory"] = homePath.string() + "/game";
	subList["assets_root"] = homePath.string() + "/assets";
	subList["natives_directory"] = homePath.string() + "/bin";

	subList["launcher_name"] = "Mingus Launcher";
	subList["launcher_version"] = "unreleased";
	subList["clientid"] = "6c36b9e4-afe8-4089-b7b9-1d8fa610b7ba";

	subList["classpath"] = javaDictator::getClasspaths(manifest);

	string mcToken = apiChecker::getMinecraftToken();
	json profile = apiChecker::getProfile();
	subList["auth_player_name"] = profile["name"];
	subList["auth_uuid"] = profile["id"];
	subList["auth_access_token"] = mcToken;
	subList["auth_xuid"] = apiChecker::getXUID();
}

json javaDictator::getJREManifest(json manifest){
	string component = manifest["javaVersion"]["component"];
	fs::current_path(homePath.string() + "/versions");
	std::ifstream fin("jreManifest.json");
	json jreList = json::parse(fin);
	fin.close();
	string computer;
	if(os::osType == "windows"){
		#if defined(_M_IX86)
			computer = "windows-x86";
		#elif defined(_M_ARM64)
			computer = "windows-arm64";
		#elif defined(_M_X64)
			computer = "windows-x64";
		#endif
	}else if(os::osType == "linux"){
		#if defined(__x86_64__) || defined(__aarch64__)
			computer = "linux";
		#elif defined(__i386__)
			computer = "linux-i386";
		#endif
	}else if(os::osType == "osx"){
		#if defined(__x86_64__)
			computer = "mac-os";
		#elif defined(__aarch64__)
			computer = "mac-os-arm64";
		#endif
	}
	assert(computer != "" && "Computer type not found for Java Runtime");
	assert(jreList.contains(computer) && "JRE manifest does not contain the computer type");
	vector<json> runtime = jreList[computer][component];
	assert(!runtime.empty() && "No java runtime found for this computer type");
	string url = runtime.at(0)["manifest"]["url"];
	cpr::Response r = cpr::Get(cpr::Url{url});
	return json::parse(r.text);
}

void javaDictator::downloadJRE(json jreManifest){
	fs::current_path(homePath.string() + "/runtime");
	for(auto j : jreManifest["files"].items()){
		json fileSpecs = j.value();
		string name = j.key();
		if(fileSpecs["type"] == "directory"){
			fs::create_directory(name);
		} else if(fileSpecs["type"] == "file"){
			string url = fileSpecs["downloads"]["raw"]["url"];
			string hash = fileSpecs["downloads"]["raw"]["sha1"];
			checkAndDownloadFile(name, url, hash);
		} else{
			throw std::runtime_error("Unknown file type in JRE");
		}
	}
}

void javaDictator::getArgs(string type, json argsJson){
	vector<string> args;
	if(type == "default-user-jvm"){
		args = defaultJvm;
	}else if(type == "game"){
		args = game;
	}else if(type == "jvm"){
		args = jvm;
	}
	for(auto j : argsJson){
		bool allow = false;
		if(j.is_string()){
			args.push_back(subArg(j.get<string>()));
		}else{
			if(j.contains("rules")){
				allow = rulesCheck(j["rules"]);
			}else{
				allow = true;
			}
			if(allow){
				if(j["value"].is_string()){
					args.push_back(subArg(j["value"]));
				}else{
					vector<string> values = j["value"];
					for(string str : values){
						args.push_back(subArg(str));
					}
				}
			}
		}
	}
	if(type == "default-user-jvm"){
		defaultJvm = args;
	}else if(type == "game"){
		game = args;
	}else if(type == "jvm"){
		jvm = args;
	}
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
				throw std::runtime_error("Feature list does not contain required feature");
			}
			bool supportsFeature = featureList[feat] == rule["features"][feat];
			if(supportsFeature){
				return rule["action"] == "allow";
			}
		}
	}
	return false;
}

string javaDictator::getClasspaths(json manifest){
	string id = manifest["id"];
	string cp = homePath.string() + "/versions/" + id + "/" + id + ".jar";
	string sep;
	if(os::osType == "windows"){
		sep = ";";
	}else{
		sep = ":";
	}
	for(string str : librarian::libs){
		cp += sep + homePath.string() + "/libraries/" + str;
	}
	return cp;
}

string javaDictator::subArg(string arg){
	while(arg.find("$") != string::npos){
		string sub = arg.substr(arg.find("{") + 1, arg.find("}") - (arg.find("{") + 1));
		if(!subList.contains(sub)){
			throw std::runtime_error("Error: Sub arg " + sub + " not in sub list");
		}
		arg = arg.substr(0, arg.find("$")) + subList[sub].get<string>() + arg.substr(arg.find("}") + 1);
	}
	return arg;
}

void javaDictator::addLoggingArg(string arg, string path){
	subList["path"] = path;
	jvm.push_back(subArg(arg));
}

string javaDictator::getCommand(json manifest){
	string jvm;
	string gm;
	for(string str : javaDictator::defaultJvm){
		jvm += "\"" + str + "\" ";
	}
	for(string str : javaDictator::game){
		gm += "\"" + str + "\" ";
	}
	for(string str : javaDictator::jvm){
		jvm += "\"" + str + "\" ";
	}
	return jvm + manifest["mainClass"].get<string>() + " " + gm;
}