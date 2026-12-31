#pragma once
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

class versionManager{
	public:
		static void downloadVersionListAndJavaRuntime();
		static nlohmann::json getLatestManifest(bool snapshot);
		static nlohmann::json getVersionManifest(std::string version);

	private:
		static int findVersion(std::string version, std::vector<nlohmann::json> doc);
};