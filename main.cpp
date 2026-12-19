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
	versionManager::downloadVersionList();
	json manifest = versionManager::getLatestManifest(false);
	assetManager::downloadAssetIdx(manifest);
	assetManager::downloadAssets(manifest);
	assetManager::downloadLoggingXML(manifest);
	librarian::setOS();
	librarian::downloadLibraries(manifest);
	return 0;
}