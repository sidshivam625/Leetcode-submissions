class Solution {
public:
    int numberOfSubstrings(string s, int k) {  
        int l = 0; 
        int r = 0; 
        int n = s.size();
        int total = 0; 
        unordered_map<char,int> count;
        while(r<n) { 
            count[s[r]]++; 
            if(count[s[r]]==k) { 
                
            

            while(l<=r && count[s[r]]==k) { 
                total = total + (n-r);
                count[s[l]]--; 
                l++; 
                

            } 
            } 
            r++;
        } 


        return total;

        
        
    }
};