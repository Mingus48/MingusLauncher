#pragma once
#include <nlohmann/json.hpp>
#include <vector>
#include <string>

class javaDictator{
	public:
		static void downloadJRE(nlohmann::json jreManifest);
		static std::vector<std::string> getArgs();
		static void setupFeatureList(nlohmann::json manifest);
		static void setupSubList(nlohmann::json manifest);

	private:
		static nlohmann::json featureList;
		static nlohmann::json subList;
		static bool rulesCheck(nlohmann::json rules);
};