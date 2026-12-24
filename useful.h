#pragma once
#include <string>
#include <cpr/cpr.h>

std::string hashFile(std::string fileName);

std::string downloadToFile(std::string filePath, cpr::Url url, std::string hash);

std::string downloadToFile(std::string filePath, cpr::Url url);

class os{
	public:
		static std::string osType;
		static std::string archType;
		static void osSetup();
		static bool isNewerThan(std::string version);
};