#include <iostream>
#include <nlohmann/json.hpp>
#include <cpr/cpr.h>
#include <vector>
#include <string>
#include <filesystem>
#include <fstream>
#include <sstream>
#include "versionManager.h"
#include "assetManager.h"
#include "librarian.h"
#include "useful.h"

namespace fs = std::filesystem;
using json = nlohmann::json;
using std::string;
using std::vector;
using std::cout;

/// <summary>
/// Needs to have support for older versions, such as:
/// - Client Mappings(obfuscation maps) in downloads(~1.14.4 - 26.1 snap1)
/// - Old Libraries(very old bin folder until ~1.5.2, then old style until ~1.19 pre1)
/// </summary>

int main(){
	fs::current_path("C:\\Users\\Prahlad P\\C++\\test");
	/*versionManager::downloadVersionList();
	json manifest = versionManager::getLatestManifest(false);
	cout << "Secured Manifest\n";
	assetManager::downloadAssetIdx(manifest);
	assetManager::downloadAssets(manifest);
	assetManager::downloadLoggingXML(manifest);
	cout << "Secured Assets\n";
	librarian::setOS();
	librarian::downloadLibraries(manifest);
	cout << "Secured Libraries\n";*/
	cpr::Response r = cpr::Get(cpr::Url{"https://piston-meta.mojang.com/v1/packages/d441e0e6d05f3cb87d3c522fa257734ea3c4260c/manifest.json"});
	json jreManifest = json::parse(r.text);
	fs::current_path("C:\\Users\\Prahlad P\\C++\\test\\jre");
	for(auto j : jreManifest["files"].items()){
		json fileSpecs = j.value();
		string name = j.key();
		if(fileSpecs["type"] == "directory"){
			if(!fs::directory_entry(name).exists()){
				fs::create_directory(name);
			}
		}else if(fileSpecs["type"] == "file"){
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
	return 0;
}