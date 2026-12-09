class Solution {
public:
    vector<vector<string>> ans;
    unordered_map<string, vector<string>> parent;
    string begin;

    void backtrack(string word, vector<string>& path){
        if(word== begin){
            vector<string> temp= path;
            reverse(temp.begin(), temp.end());
            ans.push_back(temp);
            return;
        }

        for(string p: parent[word]){
            path.push_back(p);
            backtrack(p, path);
            path.pop_back();
        }
    }

    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList){
        ans.clear();
        parent.clear();
        begin=beginWord;

        unordered_set<string> st(wordList.begin(), wordList.end());

        if(!st.count(endWord)) return ans;
        queue<string> q;
        q.push(beginWord);
        st.erase(beginWord);

        bool found= false;

        while(!q.empty() && !found){
            int sz= q.size();
            unordered_set<string> used;

            for(int i= 0; i< sz; i++){
                string curr= q.front();
                q.pop();

                for(int j= 0; j< curr.size(); j++){
                    string word= curr;
                    char original= word[j];

                    for(char ch= 'a'; ch<= 'z'; ch++){
                        if(ch== original) continue;

                        word[j]= ch;

                        if(st.count(word)){
                            parent[word].push_back(curr);

                            if(used.insert(word).second) 
                                q.push(word);

                            if(word== endWord) 
                                found= true;
                        }
                    }
                }
            }
            for(string word: used) 
                st.erase(word);
        }

        if(found){
            vector<string> path= {endWord};
            backtrack(endWord, path);
        }

        return ans;
    }
};
