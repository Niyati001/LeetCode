class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        unordered_map<char, unordered_set<char>> mp;

        for(auto &p: mappings) 
            mp[p[0]].insert(p[1]);

        int n= s.size();
        int m= sub.size();

        for(int i= 0; i<= n- m; i++){
            bool possible = true;

            for(int j=0; j< m; j++){
                char original= sub[j];
                char target= s[i+j];

                if(original== target) 
                    continue;

                if(mp.find(original)== mp.end() || mp[original].find(target)== mp[original].end()){
                    possible= false;
                    break;
                }
            }

            if(possible) 
                return true;
        }

        return false;
    }
};
