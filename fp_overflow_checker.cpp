#include <iostream>
#include <string>
#include <bitset>
#include <cstring>
#include <cstdint>
using namespace std;

string floatToBinary(float value) {
    uint32_t bits;
    memcpy(&bits, &value, sizeof(float));
    bitset<32> b(bits);
    string s = b.to_string();
    return s.substr(0, 1) + " " + s.substr(1, 8) + " " + s.substr(9, 23);
}

int getBiasedExponent(float value) {
    uint32_t bits;
    memcpy(&bits, &value, sizeof(float));
    return (bits >> 23) & 0xFF;
}

float getThreshold(float loopCounter) {
    int counterExp = getBiasedExponent(loopCounter);
    int thresholdExp = counterExp + 24;

    uint32_t thresholdBits = thresholdExp << 23;
    float threshold;
    memcpy(&threshold, &thresholdBits, sizeof(float));
    return threshold;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cout << "usage: ./fp_overflow_checker loop_bound loop_counter\n\n";
        cout << "    loop_bound is a positive floating-point value\n";
        cout << "    loop_counter is a positive floating-point value\n";
        return 0;
    }

    float loopBound = stof(argv[1]);
    float loopCounter = stof(argv[2]);

    cout << "Loop bound: " << floatToBinary(loopBound) << endl;
    cout << "Loop counter: " << floatToBinary(loopCounter) << endl;
    cout << endl;

    float threshold = getThreshold(loopCounter);

    if (loopBound >= threshold) {
        cout << "Warning: Possible overflow!" << endl;
        cout << "Overflow threshold:" << endl;
        cout << threshold << endl;
        cout << floatToBinary(threshold) << endl;
    }
    else {
        cout << "There is no overflow!" << endl;
    }

    return 0;
}