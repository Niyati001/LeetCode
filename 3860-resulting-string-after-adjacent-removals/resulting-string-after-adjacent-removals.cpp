class Solution {
public:
    bool consecutive(char a, char b) {
        if (abs(a - b) == 1) {
            return true;
        }

        if ((a == 'a' && b == 'z') ||
            (a == 'z' && b == 'a')) {
            return true;
        }

        return false;
    }

    string resultingString(string s) {
        string st = "";

        for (int i = 0; i < s.size(); i++) {

            if (!st.empty() && consecutive(st.back(), s[i])) {
                st.pop_back();
            }
            else {
                st.push_back(s[i]);
            }
        }

        return st;
    }
};
