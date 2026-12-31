#include <iostream>
#include <nlohmann/json.hpp>
#include <cpr/cpr.h>
#include <string>
#include <vector>
#include <filesystem>
#include <fstream>
#include <openssl\sha.h>
#include <sstream>
#include <stdexcept>
#include "useful.h"

namespace fs = std::filesystem;
using json = nlohmann::json;
using std::string;
using std::vector;
using std::cout;

/// <summary>
/// needs actual os newer script!!!
/// needs better download
/// </summary>

string hashFile(string fileName){
	std::ifstream fin(fileName, std::ios::binary);
	auto size = fs::file_size(fileName);
	unsigned char hash[SHA_DIGEST_LENGTH];
	vector<unsigned char> carry(size);
	fin.read(reinterpret_cast<char*>(carry.data()), size);
	SHA1(carry.data(), (int)size, hash);
	std::ostringstream ss;
	for(unsigned char c : hash){
		ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<unsigned int>(c);
	}
	fin.close();
	return ss.str();
}

string downloadToFile(string filePath, cpr::Url url, string hash){
	//check for connection
	std::ofstream fout(filePath + "1", std::ios::binary);
	cpr::Response r = cpr::Download(fout, url);
	fout.close();
	if(hash != "none"){
		string resultHash = hashFile(filePath + "1");
		if(resultHash != hash){
			throw std::runtime_error("File at " + filePath + " with url " + url.str() + " had different hash than expected");
		}
	}
	fs::rename(filePath + "1", filePath);
	std::ifstream fin(filePath, std::ios::binary);
	std::ostringstream output;
	output << fin.rdbuf();
	fin.close();
	return output.str();
}

void checkAndDownloadFile(string filePath, cpr::Url url, string hash){
	if(!fs::directory_entry(filePath).exists()){
		downloadToFile(filePath, url, hash);
	}else if(hashFile(filePath) != hash){
		downloadToFile(filePath, url, hash);
	}
}

string os::osType = "";
string os::archType = "";

void os::osSetup(){
#if defined(_WIN32)
	osType = "windows";
#elif defined(__APPLE__)
	osType = "osx";
#elif defined(__linux__)
	osType = "linux";
#else	
	#error "Error: OS type not found"
#endif
#if defined(_WIN64) || defined(__x86_64__) || defined(__aarch64__)
	archType = "x64";
#elif defined(_M_IX86) || defined(__i386__) || defined(__arm__)
	archType = "x86";
#else
	#error "Error: Arch type not found"
#endif
}

bool os::isNewerThan(string version){
	//needs actual script
	return true;
}