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
#include <utility>
#include <cstdlib>
#include "versionManager.h"
#include "assetManager.h"
#include "librarian.h"
#include "javaDictator.h"
#include "apiChecker.h"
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
	fs::current_path(homePath);
	os::osSetup();

	versionManager::downloadVersionList();
	json manifest = versionManager::getLatestManifest(false);
	cout << "Secured Manifest\n";

	assetManager::downloadAssetIdx(manifest);
	assetManager::downloadAssets(manifest);
	assetManager::downloadLoggingXML(manifest);
	cout << "Secured Assets\n";

	librarian::downloadLibraries(manifest);
	cout << "Secured Libraries\n";

	cpr::Response r = cpr::Get(cpr::Url{"https://piston-meta.mojang.com/v1/packages/d441e0e6d05f3cb87d3c522fa257734ea3c4260c/manifest.json"});
	json jreManifest = json::parse(r.text);
	javaDictator::downloadJRE(jreManifest);
	cout << "Secured JRE\n";

	javaDictator::setupFeatureList(manifest);
	javaDictator::setupSubList(manifest);
	for(auto j : manifest["arguments"].items()){
		javaDictator::getArgs(j.key(), j.value());
	}

	string jvm;
	string gm;
	for(string s : javaDictator::defaultJvm){
		jvm += "\"" + s + "\" ";
	}
	for(string s : javaDictator::game){
		gm += "\"" + s + "\" ";
	}
	for(string s : javaDictator::jvm){
		jvm += "\"" + s + "\" ";
	}
	string cmd = jvm + manifest["mainClass"].get<string>() + " " + gm;
	int status;
	if(os::osType == "windows"){
		fs::current_path(homePath);
		std::ofstream fout("launchGame.txt");
		fout << cmd;
		fout.close();
		cmd = "\"\"" + homePath.string() + "/jre/bin/java.exe\" @\"" + homePath.string() + "/launchGame.txt\"\"";
		status = std::system(cmd.c_str());
	}else{
		cmd = "\"" + homePath.string() + "/jre/bin/java.exe\" " + cmd;
		status = std::system(cmd.c_str());
	}
	cout << status << "\n";
	return 0;
}