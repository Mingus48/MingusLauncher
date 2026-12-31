#pragma once
#include <string>
#include <nlohmann/json.hpp>

class apiChecker{
	public:
		static std::string getOauthToken();
		static std::string getXboxLiveToken();
		static std::string getXSTSToken();
		static std::string getMinecraftToken();
		static std::string getXUID();
		static nlohmann::json getProfile();
		static bool ownsTheGame();

	private:
		static nlohmann::json profile;
		static nlohmann::json newOauthToken();
		static nlohmann::json refreshOauthToken(std::string refreshToken);
};