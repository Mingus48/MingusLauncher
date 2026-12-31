#pragma once
#include <nlohmann/json.hpp>
#include <vector>
#include <string>

class javaDictator{
	public:
		static nlohmann::json getJREManifest(nlohmann::json manifest);
		static void downloadJRE(nlohmann::json jreManifest);
		static void getArgs(std::string type, nlohmann::json argsJson);
		static void setupFeatureList(nlohmann::json manifest);
		static void setupSubList(nlohmann::json manifest);
		static void addLoggingArg(std::string arg, std::string path);
		static std::string getCommand(nlohmann::json manifest);

	private:
		static nlohmann::json featureList;
		static nlohmann::json subList;
		static std::vector<std::string> defaultJvm;
		static std::vector<std::string> game;
		static std::vector<std::string> jvm;
		static bool rulesCheck(nlohmann::json rules);
		static std::string getClasspaths(nlohmann::json manifest);
		static std::string subArg(std::string arg);
};