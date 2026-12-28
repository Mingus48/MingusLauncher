#pragma once
#include <string>
#include <nlohmann/json.hpp>

class apiChecker{
	public:
		static std::string getOauthToken();
		static nlohmann::json newOauthToken();
		static nlohmann::json refreshOauthToken(std::string refreshToken);
		static std::string getXboxLiveToken();
		static std::string getXSTSToken();
		static std::string getMinecraftToken();
		static std::string getXUID();
		static nlohmann::json getProfile(std::string mcToken);

	private:
		static std::string oauthAccessToken;
		static std::string oauthRefreshToken;
		static std::string uHash;
};