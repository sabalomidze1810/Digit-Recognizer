#pragma once
#include "mnist.h"

int distance(const Sample&a, const Sample&b);

int classifyNearest(const Sample& x, const std::vector <Sample>& train);

double testAccuracy(const std::vector <Sample>& test, const std::vector<Sample>& train, int n);

int classify(const float pixels[784], const std::vector<Sample>& train);