#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <climits>
#include "day.h"


int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::printf("Hello, World!\n");
    
    std::vector<std::string> data = getDataArray("/mnt/c/Users/red30/Documents/Development/AdventOfCode26/day-1/day1-data.txt");
    std::printf("Data size: %d\n", data.size());
    int product = getProductOfTopThree(data);
    std::printf("Product of top three: %d\n", product);
    int bottomProduct = getProductOfBottomThree(data);
    std::printf("Product of bottom three: %d\n", bottomProduct);
    return 0;
}

std::vector<std::string> getDataArray(std::string filename) {
    std::string myText;
    std::vector<std::string> data;
    std::ifstream inFile(filename);

    while (std::getline(inFile, myText)) {
        if (!myText.empty() && myText.back() == '\r') {
            myText.pop_back();
        }
        if (!myText.empty()) {
            data.push_back(myText);
        }
    }

    return data;
}

std::unordered_map<std::string, int> getOccurrences(const std::vector<std::string>& data) {
    std::unordered_map<std::string, int> occurrences;
    for (const std::string& str : data) {
        occurrences[str]++;
    }
    return occurrences;
}

int getProductOfTopThree(std::vector<std::string> data) {
    std::unordered_map<std::string, int> occurrences = getOccurrences(data);

    int highest = 0, secondHighest = 0, thirdHighest = 0;
    std::string top1, top2, top3;

    for (const auto& [key, count] : occurrences) {
        if (count > highest) {
            thirdHighest = secondHighest;
            top3 = top2;
            secondHighest = highest;
            top2 = top1;
            highest = count;
            top1 = key;
        } else if (count > secondHighest) {
            thirdHighest = secondHighest;
            top3 = top2;
            secondHighest = count;
            top2 = key;
        } else if (count > thirdHighest) {
            thirdHighest = count;
            top3 = key;
        }
    }

    return std::stoi(top1) * std::stoi(top2) * std::stoi(top3);
}

int getProductOfBottomThree(std::vector<std::string> data) {
    std::unordered_map<std::string, int> occurrences = getOccurrences(data);

    int lowest = INT_MAX, secondLowest = INT_MAX, thirdLowest = INT_MAX;
    std::string bottom1, bottom2, bottom3;

    for (const auto& [key, count] : occurrences) {
        if (count < lowest) {
            thirdLowest = secondLowest;
            bottom3 = bottom2;
            secondLowest = lowest;
            bottom2 = bottom1;
            lowest = count;
            bottom1 = key;
        } else if (count < secondLowest) {
            thirdLowest = secondLowest;
            bottom3 = bottom2;
            secondLowest = count;
            bottom2 = key;
        } else if (count < thirdLowest) {
            thirdLowest = count;
            bottom3 = key;
        }
    }

    return std::stoi(bottom1) * std::stoi(bottom2) * std::stoi(bottom3);
}
