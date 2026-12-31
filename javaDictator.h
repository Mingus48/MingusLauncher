#pragma once
#include <nlohmann/json.hpp>
#include <vector>
#include <string>

class javaDictator{
	public:
		static void downloadJRE(nlohmann::json jreManifest);
		static void getArgs(std::string type, nlohmann::json argsJson);
		static void setupFeatureList(nlohmann::json manifest);
		static void setupSubList(nlohmann::json manifest);
		static void addLoggingArg(std::string arg, std::string path);
		static nlohmann::json getJREManifest(nlohmann::json manifest);
		static std::vector<std::string> defaultJvm;
		static std::vector<std::string> game;
		static std::vector<std::string> jvm;

	private:
		static nlohmann::json featureList;
		static nlohmann::json subList;
		static bool rulesCheck(nlohmann::json rules);
		static std::string getClasspaths(nlohmann::json manifest);
		static std::string subArg(std::string arg);
};