#pragma once
#include <nlohmann\json.hpp>

class assetManager{
	public:
		static void downloadAssetIdx(nlohmann::json manifest);
		static void downloadAssets(nlohmann::json manifest);
		static void downloadLoggingXML(nlohmann::json manifest);
};