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

int main(){
	fs::current_path("C:\\Users\\Prahlad P\\C++\\test");
	versionManager::downloadVersionList();
	json manifest = versionManager::getLatestManifest(false);
	//cout << hashFile("C:\\Users\\Prahlad P\\C++\\test\\versions\\26.3\\26.3.json") << "\n";
	//cout << manifest << "\n";
	/*fs::current_path("C:\\Users\\Prahlad P\\C++\\test");
	if(!fs::directory_entry("assets").exists()){
		fs::create_directory("assets");
	}
	fs::current_path("assets");
	if(!fs::directory_entry("indexes").exists()){
		fs::create_directory("indexes");
	}
	fs::current_path("indexes");
	json assetIdx;
	cout << manifest["assetIndex"]["id"].get<string>();
	if(!fs::directory_entry(manifest["assets"] + ".json").exists()){
		std::ofstream fout(manifest["assetIndex"]["id"].get<string>() + ".json");
		//compare SHA1
		//cpr::Response r = cpr::Download(fout, cpr::Url(manifest["assetIndex"]["url"].get<string>()));
	}*/
	return 0;
}