#include <iostream>
#include <nlohmann/json.hpp>
#include <cpr/cpr.h>
#include <vector>
#include <string>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include "versionManager.h"
#include "assetManager.h"
#include "librarian.h"
#include "javaDictator.h"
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
	os::osSetup();
	versionManager::downloadVersionList();
	json manifest = versionManager::getLatestManifest(false);
	cout << "Secured Manifest\n";
	/*assetManager::downloadAssetIdx(manifest);
	assetManager::downloadAssets(manifest);
	assetManager::downloadLoggingXML(manifest);
	cout << "Secured Assets\n";
	librarian::setOS();
	librarian::downloadLibraries(manifest);
	cout << "Secured Libraries\n";*/
	/*cpr::Response r = cpr::Get(cpr::Url{"https://piston-meta.mojang.com/v1/packages/d441e0e6d05f3cb87d3c522fa257734ea3c4260c/manifest.json"});
	json jreManifest = json::parse(r.text);
	javaDictator::downloadJRE(jreManifest);
	cout << "Secured JRE\n";*/
	javaDictator::setupFeatureList(manifest);
	javaDictator::setupSubList(manifest);
	//javaDictator::setupFeatureList(manifest);
	return 0;
}