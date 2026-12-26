#pragma once
#include <cstdint>
#include <string>
#include <vector>

// Writes an 8-bit grayscale PNG (uncompressed deflate, no dependencies).
bool writeGrayPng(const std::string &path, int w, int h, const std::vector<uint8_t> &pixels);
