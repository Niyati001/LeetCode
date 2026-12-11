class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n= s.size();
        int m= t.size();

        if(n> m) return false;

        vector<int> left(n);
        vector<int> right(n);

        int j= 0;

        for(int i= 0; i< n; i++){
            while(j< m && t[j]!= s[i])
                j++;

            left[i]= j;

            if(j<m) j++;
        }

        j= m-1;

        for(int i= n-1; i>= 0; i--){
            while (j>= 0 && t[j]!= s[i]){
                j--;
            }

            right[i]= j;

            if(j>= 0) j--;
        }

        for(int i = 0; i < n; i++){
            int before= (i==0) ? -1 : left[i-1];
            int after= (i== n-1) ? m : right[i+1];

            if(before+1 < after) 
                return true;
        }

        return false;
    }
};
