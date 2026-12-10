#pragma once
#include <string>

std::string hashFile(std::string fileName);

std::string downloadToFile(std::string filePath, cpr::Url url, std::string hash);

std::string downloadToFile(std::string filePath, cpr::Url url);