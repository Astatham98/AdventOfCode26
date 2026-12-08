#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <bits/stdc++.h>
#include "day2.h"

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

int sumIndexes(const std::vector<std::string>& data, std::string target) {
    int sum = 0;
    int index;
    std::string sdata = data[0]; 
    const int not_found = static_cast<int>(std::string::npos);
    for (size_t i = 0; i < sdata.size(); ++i) {
        // printf("Processing data[%zu]: %s\n", i, data[i].c_str());
        if (sdata[i] == target[0]) {
            index = target.length();
        } else {
            index = target.find(sdata[i]);
        }
        if (index == not_found) {
            std::cerr << "Character '" << sdata[i] << "' not found in target string '" << target << "'." << std::endl;
            throw std::invalid_argument("Character not found in target string");
        }
        sum += static_cast<int>(index);
        target = target.substr(index) + target.substr(0, index); 
    }
    return sum;
}

int getMaxLengthOfStrings(const std::vector<std::string>& data, std::string target) {
    const std::string maxDistanceString = "rvbgyo";
    std::string sdata = data[0];
    std::string new_str = sdata;
    int ptr = 0;
    for (int i = 0; i < maxDistanceString.length(); ++i) {
        char c = maxDistanceString[i];
        while (sdata.find(c) != std::string::npos) {
            int idx = sdata.find(c);
            new_str[ptr] = sdata[idx];
            sdata[idx] = ' '; // Mark this character as used
            ptr++;
        }
    }
    // bit stupid but it works
    std::vector<std::string> new_data = {new_str};
    return sumIndexes(new_data, "roygbv");
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<std::string> data = getDataArray("/mnt/c/Users/red30/Documents/Development/AdventOfCode26/day-2/day2-data.txt");
    int result = sumIndexes(data, "roygbv");
    std::cout << "Result: " << result << std::endl;
    int maxLength = getMaxLengthOfStrings(data, "roygbv");
    std::cout << "Max Length: " << maxLength << std::endl;
    return 0;
}