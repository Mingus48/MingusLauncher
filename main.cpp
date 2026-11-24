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

int main(){
	fs::current_path("C:\\Users\\Prahlad P\\C++\\test");
	cout << fs::current_path() << "\n";
	downloadVersionList();
	json manifest = getLatestManifest(false);
	cout << manifest << "\n";
	return 0;
}