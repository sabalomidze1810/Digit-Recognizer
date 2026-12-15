#include "mnist.h"
#include <iostream>

int main(){
    std::vector<Sample> train;
    std::vector<Sample> test;

    std::string folder = "data/";

    if (!loadMnist(folder + "train-images.idx3-ubyte", folder + "train-labels.idx1-ubyte", train)) {
        std::cout << "loading train failed\n";
        return 1;
    }
    if (!loadMnist(folder + "t10k-images.idx3-ubyte", folder + "t10k-labels.idx1-ubyte", test)) {
        std::cout << "loading test failed\n";
        return 1;
    }

    std::cout << "train: " << train.size() << "\n";
    std::cout << "test: " << test.size() << "\n";
}