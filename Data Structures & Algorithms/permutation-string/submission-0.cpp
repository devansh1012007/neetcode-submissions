/*
So basically make a freq hash map for s1 and itrate the window of len = s1.length() while maintaing a hash map of the window and compare the two hash maps.
doing this with vector will a a bit faster but same time complexity O(n).  
*/

#include <string>
#include <unordered_map>
using namespace std;

class Solution {
public:
    bool checkInclusion(string s1, string s2) {
        if (s1.length() > s2.length()) {
            return false;
        }

        unordered_map<char, int> s1Count;
        unordered_map<char, int> s2Count;

        for (size_t i = 0; i < s1.length(); i++) {
            s1Count[s1[i]]++;
            s2Count[s2[i]]++;
        }

        int matches = 0;
        int required = static_cast<int>(s1Count.size());
        for (const auto& [ch, cnt] : s1Count) {
            if (s2Count[ch] == cnt) {
                matches++;
            }
        }

        size_t l = 0;
        for (size_t r = s1.length(); r < s2.length(); r++) {
            if (matches == required) {
                bool mapsEqual = (s1Count.size() == s2Count.size());
                if (mapsEqual) {
                    for (const auto& [ch, cnt] : s1Count) {
                        auto it = s2Count.find(ch);
                        if (it == s2Count.end() || it->second != cnt) {
                            mapsEqual = false;
                            break;
                        }
                    }
                }
                if (mapsEqual) {
                    return true;
                }
            }

            char inChar = s2[r];
            s2Count[inChar]++;
            if (s1Count.count(inChar)) {
                if (s2Count[inChar] == s1Count[inChar]) {
                    matches++;
                } else if (s2Count[inChar] == s1Count[inChar] + 1) {
                    matches--;
                }
            }

            char outChar = s2[l];
            if (s1Count.count(outChar)) {
                if (s2Count[outChar] == s1Count[outChar]) {
                    matches--;
                } else if (s2Count[outChar] - 1 == s1Count[outChar]) {
                    matches++;
                }
            }
            s2Count[outChar]--;
            if (s2Count[outChar] == 0) {
                s2Count.erase(outChar);
            }

            l++;
        }

        if (matches != required || s1Count.size() != s2Count.size()) {
            return false;
        }
        for (const auto& [ch, cnt] : s1Count) {
            auto it = s2Count.find(ch);
            if (it == s2Count.end() || it->second != cnt) {
                return false;
            }
        }
        return true;
    }
};