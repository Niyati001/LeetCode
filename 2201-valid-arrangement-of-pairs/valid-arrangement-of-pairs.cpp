class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> indegree, outdegree;

        for (auto &p : pairs){
            int u= p[0];
            int v= p[1];

            adj[u].push_back(v);

            outdegree[u]++;
            indegree[v]++;
        }

        int start=pairs[0][0];

        for(auto &it: outdegree){
            int node= it.first;

            if(outdegree[node]- indegree[node]== 1){
                start= node;
                break;
            }
        }
        stack<int> st;
        vector<int> path;

        st.push(start);

        while(!st.empty()) {
            int node= st.top();
            if (!adj[node].empty()) {
                int nextNode= adj[node].back();
                adj[node].pop_back();

                st.push(nextNode);
            }
            else{
                path.push_back(node);
                st.pop();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;

        for (int i= 1; i< path.size(); i++) {
            ans.push_back({path[i-1], path[i]});
        }

        return ans;
    }
};
