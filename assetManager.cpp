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
	fs::current_path(homePath.string() + "/assets");
	fs::create_directory("indexes");
	fs::current_path("indexes");
	string id = manifest["assetIndex"]["id"].get<string>();
	string url = manifest["assetIndex"]["url"].get<string>();
	string hash = manifest["assetIndex"]["sha1"].get<string>();
	checkAndDownloadFile(id + ".json", url, hash);
}

void assetManager::downloadAssets(json manifest){
	fs::current_path(homePath.string() + "/assets/indexes");
	std::ifstream fin(manifest["assets"].get<string>() + ".json");
	json assetIdx = json::parse(fin);
	fin.close();
	fs::current_path(homePath.string() + "/assets");
	fs::create_directory("objects");
	fs::current_path("objects");
	json assetList = assetIdx["objects"].get<json>();
	for(auto j : assetList.items()){
		fs::current_path(homePath.string() + "/assets/objects");
		json asset = j.value();
		string hash = asset["hash"];
		string folder = hash.substr(0, 2);
		fs::create_directory(folder);
		string name = folder + "/" + hash;
		cpr::Url url = assetUrl + "/" + folder + "/" + hash;
		checkAndDownloadFile(name, url, hash);
	}
}

void assetManager::downloadLoggingXML(json manifest){
	fs::current_path(homePath.string() + "/assets");
	fs::create_directory("log_configs");
	fs::current_path("log_configs");
	string name = manifest["logging"]["client"]["file"]["id"];
	string url = manifest["logging"]["client"]["file"]["url"];
	string hash = manifest["logging"]["client"]["file"]["sha1"];
	javaDictator::addLoggingArg(manifest["logging"]["client"]["argument"], homePath.string() + "/assets/log_configs/" + name);
	checkAndDownloadFile(name, url, hash);
}