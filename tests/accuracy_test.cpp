#include "mnist.h"
#include <iostream>
#include "classifier.h"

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
	
	std::cout << "same: " << distance(train[0], train[0]) << "\n";
	std::cout << "different: " << distance(train[0], train[1]) << "\n";
	
	double acc = testAccuracy(test, train, 1000);
	std::cout << "accuracy: " << acc * 100 << "%\n";
	
	float drawing[784];
	for (int i = 0; i < 784; i++) {
		drawing[i] = test[0].pixels[i] / 255.0f;
	}
	std::cout << "classify says: " << classify(drawing, train) << "\n";
}