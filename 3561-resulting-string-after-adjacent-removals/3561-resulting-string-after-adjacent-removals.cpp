class Solution {
public:
    int nextof(char c) { return ((c - 'a' + 1) % 26 + 26) % 26; }
    int beforeof(char c) { return ((c - 'a' - 1) % 26 + 26) % 26; }
    bool isConsecutive(char c,char d){
         return (nextof(c) == d-'a' || beforeof(c)==d-'a');
    }
    string resultingString(string s) {
        int strLen = s.size();
        int start = 0, end = 1;
        vector<int> removed(strLen, 0);
        vector<int> lastIdx;
        while (end < strLen) {
            int next = nextof(s[end]);
            int before = beforeof(s[end]);
            bool change = 0;
            if ((s[start] - 'a' == before) || (s[start] - 'a' == next)) {
                removed[start] = removed[end] = 1;
                change = 1;
            }
            if (!change) {
                lastIdx.push_back(start);
                start++;
                end++;
                continue;
            }
            end++;
            int last;
            if (lastIdx.size()) {
                last = lastIdx.back();
            } else
                last = -1;
            if (last >= 0 && end < strLen ) {
                if(isConsecutive(s[last],s[end])){
                    start = last;
                    lastIdx.pop_back();
                } else{
                    start=end;
                    end+=1;
                }
            } else {
                start = end;
                end += 1;
            }
            // cout<<last<<" "<<start<<" "<<end<<"\n";
        }
        string ans = "";
        for (int i = 0; i < strLen; i++) {
            if (!removed[i]){
                // cout<<i<<" ";
                ans += s[i];
            }
        }
        return ans;
    }
};