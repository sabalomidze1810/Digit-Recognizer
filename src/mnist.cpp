#include "mnist.h"
#include <iostream>
#include <fstream>

int bigEndian(unsigned char b0, unsigned char b1, unsigned char b2, unsigned char b3) {
    return b0* 256*256*256 + b1*256*256 + b2*256 + b3;
}

bool loadMnist(const std::string& imagesPath, const std::string& labelsPath, std::vector<Sample>& samples){
	std::ifstream in(imagesPath, std::ios::binary);
	if(!in){
		std::cout << "couldn't open the file";
		return false;
	}
	
	unsigned char header[16];
	in.read((char*)header, 16);
	
	int magic = bigEndian(header[0], header[1], header[2], header[3]);
	int count = bigEndian(header[4], header[5], header[6], header[7]);
	int rows= bigEndian(header[8], header[9], header[10], header[11]);
	int columns = bigEndian(header[12], header[13], header[14], header[15]);
	
	if (magic != 2051){
		std::cout << "wrong file\n";
		return false;
	}

	std::ifstream labelsIn(labelsPath, std::ios::binary);
	if (!labelsIn) {
		std::cout << "couldn't open the labels file";
		return false;
	}
	
	unsigned char labelHeader[8];
	labelsIn.read((char*)labelHeader, 8);
	
	int labelMagic = bigEndian(labelHeader[0], labelHeader[1], labelHeader[2], labelHeader[3]);
	int labelCount = bigEndian(labelHeader[4], labelHeader[5], labelHeader[6], labelHeader[7]);
	
	if (labelMagic != 2049 || count!=labelCount){
		std::cout << "wrong file\n";
		return false;
	}
	
	for (int i=0; i<count; i++){
		Sample s;
		in.read((char*)s.pixels, 784);
		labelsIn.read((char*)&s.label, 1);
		samples.push_back(s);
	}
	
	return true;
}