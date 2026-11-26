#include <iostream>
#include <nlohmann/json.hpp>
#include <cpr/cpr.h>
#include <vector>
#include <string>
#include <filesystem>
#include <fstream>
#include "versionManager.h"

namespace fs = std::filesystem;
using json = nlohmann::json;
using std::string;
using std::vector;
using std::cout;

/// <summary>
/// Still needs SHA1 comparison, JRE
/// </summary>

cpr::Url versionList = "https://piston-meta.mojang.com/mc/game/version_manifest_v2.json";

void downloadVersionList(){
	fs::current_path("C:\\Users\\Prahlad P\\C++\\test");
	fs::directory_entry dir("versions");
	if(!dir.exists()){
		fs::create_directory("versions");
	}
	fs::current_path("versions");
	std::ofstream fout("versionManifest.json");
	cpr::Response r = cpr::Download(fout, versionList);
	fout.close();
}

string findVersion(string version, json doc){
	vector<json> versions = doc["versions"].get<vector<json>>();
	for(json j : versions){
		if(j["id"] == version){
			return j["url"];
		}
	}
	cout << "Version " << version << " does not exist, or could not be found\n";
	//Give error
	return "error";
}

json getLatestManifest(bool snapshot){
	std::ifstream mainList("versionManifest.json");
	json manifest = json::parse(mainList);
	mainList.close();
	string wanted;
	if(snapshot){
		wanted = manifest["latest"]["snapshot"];
	} else{
		wanted = manifest["latest"]["release"];
	}
	return getVersionManifest(wanted);
}

json getVersionManifest(string version){
	//make sure version is a real version before creating files
	fs::current_path("C:\\Users\\Prahlad P\\C++\\test\\versions");
	if(!fs::directory_entry(version).exists()){
		fs::create_directory(version);
	}
	fs::current_path("C:\\Users\\Prahlad P\\C++\\test\\versions\\" + version);
	if(fs::directory_entry(version + ".json").exists()){
		std::ifstream fin(version + ".json");
		json manifest = json::parse(fin);
		fin.close();
		return manifest;
	}else{
		std::ifstream mainList("C:\\Users\\Prahlad P\\C++\\test\\versions\\versionManifest.json");
		json doc = json::parse(mainList);
		mainList.close();
		cpr::Url versionUrl = findVersion(version, doc);
		std::ofstream fout(version + ".json");
		cpr::Response r = cpr::Download(fout, versionUrl);
		fout.close();
		std::ifstream fin(version + ".json");
		json manifest = json::parse(fin);
		fin.close();
		return manifest;
	}
}