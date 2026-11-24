#pragma once
#include <nlohmann/json.hpp>
#include <string>

void downloadVersionList();

std::string findVersion(std::string version, nlohmann::json doc);

nlohmann::json getLatestManifest(bool snapshot);

nlohmann::json getVersionManifest(std::string version);