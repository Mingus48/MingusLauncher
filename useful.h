#pragma once
#include <string>
#include <cpr/cpr.h>
#include <filesystem>

std::string hashFile(std::string fileName);

std::string downloadToFile(std::string filePath, cpr::Url url, std::string hash = "none");

void checkAndDownloadFile(std::string filePath, cpr::Url url, std::string hash);

static std::filesystem::path homePath = std::filesystem::path("C:/Users/Prahlad P/C++/test");

class os{
	public:
		static std::string osType;
		static std::string archType;
		static void osSetup();
		static bool isNewerThan(std::string version);
};