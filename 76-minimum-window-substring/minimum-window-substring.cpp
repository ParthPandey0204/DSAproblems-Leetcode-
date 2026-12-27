class Solution {
public:
    string minWindow(string s, string t) {
        int need[128] = {0};
        for (char c : t) need[c]++;

        int missing = t.size();
        int left = 0, start = 0, best = INT_MAX;

        for (int right = 0; right < s.size(); right++) {
            // Take s[right] into the window
            if (need[s[right]]-- > 0) missing--;

            // Window is valid, so shrink it
            while (missing == 0) {
                if (right - left + 1 < best) {
                    best = right - left + 1;
                    start = left;
                }
                // Drop s[left]
                if (++need[s[left]] > 0) missing++;
                left++;
            }
        }
        return best == INT_MAX ? "" : s.substr(start, best);
    }
};