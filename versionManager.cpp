#include <iostream>
#include <nlohmann/json.hpp>
#include <cpr/cpr.h>
#include <vector>
#include <string>
#include <filesystem>
#include <fstream>
#include "versionManager.h"
#include "useful.h"

namespace fs = std::filesystem;
using json = nlohmann::json;
using std::string;
using std::vector;
using std::cout;

/// <summary>
/// Needs errors
/// </summary>

cpr::Url versionManifest = "https://piston-meta.mojang.com/mc/game/version_manifest_v2.json";
cpr::Url jreManifest = "https://piston-meta.mojang.com/v1/products/java-runtime/2ec0cc96c44e5a76b9c8b7c39df7210883d12871/all.json";

void versionManager::downloadVersionListAndJavaRuntime(){
	fs::current_path(homePath);
	fs::directory_entry dir("versions");
	if(!dir.exists()){
		fs::create_directory("versions");
	}
	fs::current_path("versions");
	downloadToFile("versionManifest.json", versionManifest);
	downloadToFile("jreManifest.json", jreManifest);
}

json versionManager::getLatestManifest(bool snapshot){
	std::ifstream mainList("versionManifest.json");
	json manifest = json::parse(mainList);
	mainList.close();
	string wanted;
	if(snapshot){
		wanted = manifest["latest"]["snapshot"];
	}else{
		wanted = manifest["latest"]["release"];
	}
	return getVersionManifest(wanted);
}

json versionManager::getVersionManifest(string version){
	//make sure version is a real version before creating files
	fs::current_path(homePath.string() + "/versions");
	std::ifstream mainList("versionManifest.json");
	json doc = json::parse(mainList);
	mainList.close();

	vector<json> versionList = doc["versions"].get<vector<json>>();
	int idx = findVersion(version, versionList);
	if(!fs::directory_entry(version).exists()){
		fs::create_directory(version);
	}
	fs::current_path(version);
	json manifestWanted;

	string hash = versionList[idx]["sha1"];
	if(fs::directory_entry(version + ".json").exists() && hashFile(version + ".json") == hash){
		std::ifstream fin(version + ".json");
		json manifest = json::parse(fin);
		fin.close();
		manifestWanted = manifest;
	}else{
		string vUrl = versionList[idx]["url"];
		cpr::Url versionUrl = vUrl;
		manifestWanted = json::parse(downloadToFile(version + ".json", versionUrl, hash));
	}

	string jarUrl = manifestWanted["downloads"]["client"]["url"].get<string>();
	string jarHash = manifestWanted["downloads"]["client"]["sha1"].get<string>();
	if(!fs::directory_entry(version + ".jar").exists()){
		downloadToFile(version + ".jar", jarUrl, jarHash);
	} else if(hashFile(version + ".jar") != hash){
		downloadToFile(version + ".jar", jarUrl, jarHash);
	}
	return manifestWanted;
}

int versionManager::findVersion(string version, vector<json> versionList){
	for(int i = 0; i < versionList.size(); i ++){
		if(versionList[i]["id"] == version){
			return i;
		}
	}
	cout << "Version " << version << " does not exist, or could not be found\n";
	//Give error
	return -1;
}