#pragma once
#include <string>
#include <cpr/cpr.h>

std::string hashFile(std::string fileName);

std::string downloadToFile(std::string filePath, cpr::Url url, std::string hash);

std::string downloadToFile(std::string filePath, cpr::Url url);