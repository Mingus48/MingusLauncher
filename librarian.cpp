#include <iostream>
#include <nlohmann/json.hpp>
#include <string>
#include <filesystem>
#include "librarian.h"
#include "useful.h"

namespace fs = std::filesystem;
using json = nlohmann::json;
using std::string;
using std::cout;

/// <summary>
/// Still needs an actual os finder
/// Needs way better rules checking!!!
/// </summary>

string librarian::osType = "";

void librarian::setOS(){
	librarian::osType = "windows";
}

void librarian::downloadLibraries(json manifest){
	fs::current_path("C:\\Users\\Prahlad P\\C++\\test");
	if(!fs::directory_entry("libraries").exists()){
		fs::create_directory("libraries");
	}
	fs::current_path("libraries");
	for(json lib : manifest["libraries"]){
		json libFile = lib["downloads"]["artifact"];
		if(lib.contains("rules")){
			if(lib["rules"][0]["os"]["name"].get<string>() == librarian::osType){
				downloadLib(libFile["path"], libFile["url"], libFile["sha1"]);
			}
		}else{
			downloadLib(libFile["path"], libFile["url"], libFile["sha1"]);
		}
	}
}

void librarian::downloadLib(string path, string url, string hash){
	fs::current_path("C:\\Users\\Prahlad P\\C++\\test\\libraries");
	while(path.find('/') != string::npos){
		string dir = path.substr(0, path.find('/'));
		path = path.substr(path.find('/') + 1);
		if(!fs::directory_entry(dir).exists()){
			fs::create_directory(dir);
		}
		fs::current_path(dir);
	}
	if(!fs::directory_entry(path).exists()){
		downloadToFile(path, url, hash);
	}else if(hashFile(path) != hash){
		downloadToFile(path, url, hash);
	}
}