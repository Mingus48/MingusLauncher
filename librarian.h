#pragma once
#include <string>
#include <nlohmann/json.hpp>
#include <vector>

class librarian{
	public:
		static void downloadLibraries(nlohmann::json manifest);
		static std::vector<std::string> libs;

	private:
		static void downloadLib(std::string path, std::string url, std::string hash);
};