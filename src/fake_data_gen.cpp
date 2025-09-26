#include<iostream>
#include<fstream>
#include<random>

using namespace std;

int main() {
    try {
        random_device rd;
        mt19937 gen(rd());

    
        uniform_real_distribution<double> dist(0.0, 100.0);

        for(size_t i = 0; i != 30; i++) {
            cout << dist(gen) << ' ' << dist(gen) << endl;
        }

    } catch (...) {
        std::cerr << "Undefined error occured!" << endl;
    }
}