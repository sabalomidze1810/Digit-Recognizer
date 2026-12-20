#pragma once
#include <string>
#include <vector>

struct Sample {
    unsigned char label;
    unsigned char pixels[784];
};

bool loadMnist(const std::string& imagesPath, const std::string& labelsPath, std::vector<Sample>& samples);