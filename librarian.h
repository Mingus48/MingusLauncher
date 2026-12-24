#pragma once
#include <string>
#include <nlohmann/json.hpp>

class librarian{
	public:
		static std::string osType;
		static void setOS();
		static void downloadLibraries(nlohmann::json manifest);

	private:
		static void downloadLib(std::string path, std::string url, std::string hash);
};