#include <iostream>
#include <string>
#include <algorithm> // Required for std::transform
#include <cctype>    // Required for std::tolower
#include <map>
#include <vector>


std::map<int, std::vector<int>> getSubstrings(std::string str, std::string substring) {
    std::transform(str.begin(), str.end(), str.begin(),
        [](unsigned char c){ return std::tolower(c); });

    std::transform(substring.begin(), substring.end(), substring.begin(),
        [](unsigned char c){ return std::tolower(c); });
    
    int subStrIndx = 0;
    int subStrStartIndx, subStrEndIndx;
    int map_indx = 0;

    std::map<int, std::vector<int>> result;

    for (int i = 0; i < str.size(); i++) {
        int i_temp = 0;
        
        int i_latestIndex;
        int i_firstIndex = -1;

        bool full_searched = true;
        for (int sub_i = 0; sub_i < substring.size(); sub_i++) {
            if (i+i_temp >= str.size()) {full_searched = false; break;} // if str already ended but substring didn't, search yields nothing
            if (i_firstIndex == -1) {i_firstIndex = i;}
            
            if (str[i+i_temp] == substring[sub_i]) {
                i_latestIndex = i+i_temp;
                ++i_temp;
                continue; 
            }
            else{
                full_searched = false;
                break;
            }

        }
        
        if (full_searched) {
            result[map_indx++] = {i_firstIndex, i_latestIndex};
            //std::cout << "found match! ended at... " << i_latestIndex << " and started at..." << i_firstIndex;
        }
        
    }

    return result;
}