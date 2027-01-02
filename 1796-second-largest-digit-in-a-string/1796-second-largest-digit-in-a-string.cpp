class Solution {
public:
    int secondHighest(string s) {

        int largest = -1; 
        int secondlargest = -1; 
        int n = s.size();

        for(int i=0; i<n;i++ ) { 
            if(isdigit(s[i])) { 
                if((s[i]-'0')>largest) { 
                    secondlargest = largest;
                    largest = (s[i]-'0');
                }
                else if ((s[i]-'0') > secondlargest &&
                         (s[i]-'0') < largest) {

                    secondlargest = (s[i]-'0');

            
                }
            }
        } 

      

        return secondlargest;
        
    }
};