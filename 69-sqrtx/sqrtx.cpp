class Solution {
public:
    int mySqrt(int x) { 

        int low = 1; 
        int high = x; 
        int mid; 
        int ans=0;

        while(low <=high) {  
            mid = low+ (high-low)/2; 
            if(mid > x / mid) {
                high = mid-1;
            }

            else if ( mid < x/mid) { 
                ans = mid; 
                low = mid + 1;
                
                
            } 

            else { 
                return mid;
            } 
        }

         

        return ans; 
        
    }
};