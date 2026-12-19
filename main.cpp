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

int main(){
	fs::current_path("C:\\Users\\Prahlad P\\C++\\test");
	versionManager::downloadVersionList();
	json manifest = versionManager::getLatestManifest(false);
	assetManager::downloadAssetIdx(manifest);
	assetManager::downloadAssets(manifest);
	librarian::setOS();
	librarian::downloadLibraries(manifest);
	return 0;
}