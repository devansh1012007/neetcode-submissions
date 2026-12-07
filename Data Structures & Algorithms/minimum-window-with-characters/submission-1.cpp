class Solution {
public:
    string minWindow(string s, string t) {
        if (t.empty() || s.size() < t.size()) return "";

        vector<int> countT(256, 0), window(256, 0);
        int need = 0;
        for (char c : t) {
            unsigned char idx = static_cast<unsigned char>(c);
            if (countT[idx] == 0) {
                need++;
            }
            countT[idx]++;
        }

        int have = 0;
        pair<int, int> res = {-1, -1};
        int resLen = INT_MAX;
        int l = 0;

        for (int r = 0; r < static_cast<int>(s.size()); r++) {
            unsigned char rIdx = static_cast<unsigned char>(s[r]);
            window[rIdx]++;

            if (countT[rIdx] > 0 && window[rIdx] == countT[rIdx]) {
                have++;
            }

            while (have == need) {
                int curLen = r - l + 1;
                if (curLen < resLen) {
                    resLen = curLen;
                    res = {l, r};
                }

                unsigned char lIdx = static_cast<unsigned char>(s[l]);
                window[lIdx]--;
                if (countT[lIdx] > 0 && window[lIdx] < countT[lIdx]) {
                    have--;
                }
                l++;
            }
        }

        return resLen == INT_MAX ? "" : s.substr(res.first, resLen);
    }
};