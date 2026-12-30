#include <iostream>
#include <nlohmann/json.hpp>
#include <cpr/cpr.h>
#include <string>
#include <filesystem>
#include <fstream>
#include "useful.h"
#include "javaDictator.h"
#include "assetManager.h"

namespace fs = std::filesystem;
using json = nlohmann::json;
using std::string;
using std::cout;

cpr::Url assetUrl = "https://resources.download.minecraft.net";

void assetManager::downloadAssetIdx(json manifest){
	fs::current_path(homePath);
	if(!fs::directory_entry("assets").exists()){
		fs::create_directory("assets");
	}
	fs::current_path("assets");
	if(!fs::directory_entry("indexes").exists()){
		fs::create_directory("indexes");
	}
	fs::current_path("indexes");
	string id = manifest["assetIndex"]["id"].get<string>();
	string url = manifest["assetIndex"]["url"].get<string>();
	string hash = manifest["assetIndex"]["sha1"].get<string>();
	if(!fs::directory_entry(id + ".json").exists()){
		downloadToFile(id + ".json", url, hash);
	}else if(hashFile(id + ".json") != hash){
		downloadToFile(id + ".json", url, hash);
	}
}

void assetManager::downloadAssets(json manifest){
	fs::current_path(homePath.string() + "/assets/indexes");
	std::ifstream fin(manifest["assets"].get<string>() + ".json");
	json assetIdx = json::parse(fin);
	fin.close();
	fs::current_path(homePath.string() + "/assets");
	if(!fs::directory_entry("objects").exists()){
		fs::create_directory("objects");
	}
	fs::current_path("objects");
	json assetList = assetIdx["objects"].get<json>();
	for(auto j : assetList.items()){
		fs::current_path(homePath.string() + "/assets/objects");
		json asset = j.value();
		string hash = asset["hash"];
		string folder = hash.substr(0, 2);
		if(!fs::directory_entry(folder).exists()){
			fs::create_directory(folder);
		}
		fs::current_path(folder);
		cpr::Url url = assetUrl + "/" + folder + "/" + hash;
		if(!fs::directory_entry(hash).exists()){
			downloadToFile(hash, url, hash);
		}else if(hashFile(hash) != hash){
			downloadToFile(hash, url, hash);
		}
	}
}

void assetManager::downloadLoggingXML(json manifest){
	fs::current_path(homePath.string() + "/assets");
	if(!fs::directory_entry("log_configs").exists()){
		fs::create_directory("log_configs");
	}
	fs::current_path("log_configs");
	string name = manifest["logging"]["client"]["file"]["id"];
	string url = manifest["logging"]["client"]["file"]["url"];
	string hash = manifest["logging"]["client"]["file"]["sha1"];
	javaDictator::addLoggingArg(manifest["logging"]["client"]["argument"], homePath.string() + "/assets/log_configs/" + name);
	if(!fs::directory_entry(name).exists()){
		downloadToFile(name, url, hash);
	}else if(hashFile(name) != hash){
		downloadToFile(name, url, hash);
	}
}