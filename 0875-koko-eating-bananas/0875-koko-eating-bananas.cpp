class Solution {
public:
    int minEatingSpeed(vector<int>& piles, int h) { 

        int low = 1; 
        int high = *max_element(piles.begin(),piles.end()); 
        int ans = 0;

        while(low<=high) { 
            int mid = low + (high-low)/2; 
            if(check_total(mid,h,piles)) { 
                ans = mid;
                high = mid-1; 

            }
            else { 
                low = mid+1;
            }
        } 

        return ans;


        
    } 

    bool check_total(int t, int h,vector<int>& piles) { 
        long hours = 0; 
        int n = piles.size();
        for(int i=0;i<n;i++) { 
            double temp = (double)piles[i]/t; 
            hours = hours + ceil(temp);
        } 

        if(hours<=h) { 
            return true;
        }

        return false;
    }


};