#include "classifier.h"
#include <iostream>

int distance(const Sample& a, const Sample& b){
	int total = 0;
	for(int i=0; i<784; i++){
		int difference = (int)a.pixels[i] - (int)b.pixels[i];
		total += difference * difference;
	}
	return total;
}

int classifyNearest(const Sample& x, const std::vector<Sample>& train){
	int best_distance = 2000000000;
	int best_label = -1;
	for (int i=0; i<train.size(); i++){
		int d = distance(x, train[i]);
		if (d < best_distance){
			best_distance = d;
			best_label = train[i].label;
		}
	}
	return best_label;
}

int classifyKnn3(const Sample& x, const std::vector <Sample>& train){
	int best_distance[3]  = {2000000000, 2000000000, 2000000000};
	int best_label[3] = {-1, -1, -1};
	for (int i=0; i<train.size(); i++){
		int d = distance(x, train[i]);
		if (d < best_distance[0]){
			best_distance[2] = best_distance[1];
			best_distance[1] = best_distance[0];
			best_distance[0] = d;
			best_label[2] = best_label[1];
			best_label[1] = best_label[0];
			best_label[0] = train[i].label;
		}
		else if(d < best_distance[1]){
			best_distance[2] = best_distance[1];
			best_distance[1] = d;
			best_label[2] = best_label[1];
			best_label[1] = train[i].label;
		}
		else if(d<best_distance[2]){
			best_distance[2] = d;
			best_label[2] = train[i].label;
		}
	}
	
	int votes[10] = {0};
	for (int j=0; j<3; j++){
		votes[best_label[j]]++;
	}
	
	int winner = best_label[0];
	for(int digit=0; digit<10; digit++){
		if (votes[digit] > votes[winner]){
			winner = digit;	
		}
	}
	
	int ink = 0;
	for (int i = 0; i < 784; i++) {
		ink += x.pixels[i];
	}
	std::cout << "ink: " << ink
	          << "  nearest: " << best_label[0] << " (" << best_distance[0] << ")"
	          << ", " << best_label[1] << " (" << best_distance[1] << ")"
	          << ", " << best_label[2] << " (" << best_distance[2] << ")\n";
	
	return winner;
}

double testAccuracy(const std::vector <Sample>& test, const std::vector<Sample>& train, int n){
	int correct = 0;
	for (int i=0; i<n; i++){
		int guess = classifyKnn3(test[i], train);
		if (guess == test[i].label){
			correct++;
		}
	}
	double accuracy = (double)correct / n;
	
	return accuracy;
}


int classify(const float pixels[784], const std::vector<Sample>& train) {
    Sample s;

    for (int i = 0; i < 784; i++) {
        s.pixels[i] = (unsigned char)(pixels[i] * 255);
    }

    return classifyKnn3(s, train);
}