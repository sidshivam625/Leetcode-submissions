class Solution {
public:
    int minDays(vector<int>& nums, int m, int k) { 
        // cases when its not gonna work
        //1. no of flowers ar eless that whats required. 

        if((long)nums.size() < (long)m*k) { 
            return -1;
        }

        
        // the minimum number of days can only be in the range of lowest day to highest day so we take those two days as our threshold. 
        int low = *min_element(nums.begin(),nums.end()); 
        int high = *max_element(nums.begin(),nums.end());  

        // if works at one . then it shall work at any day greater than that. 
        int day = -1;
        while(low <= high) { 
            int mid = low + (high-low)/2; 
            if (check(mid,nums,m,k)) { 
                day = mid; 
                high = mid-1;
            }
            else { 
                low = mid+1;
            }

        } 


        return day;

        
        
    } 

    bool check(int x,vector<int>& nums, int m, int k ) { 
        int i = 0; 
        int n = nums.size();
        int count = 0;
        while(i<=n-k) { 
            
            if(nums[i] <=x) { 
                bool adj = true;
                for(int j=0; j<k; j++) { 
                    if(nums[i+j]>x) { 
                        adj = false; 
                        i = i+j+1;
                        break;
                    }
                }

                if(adj == true) { 
                    count++; 
                    i = i+k;
                }
                
            } 
            else { 
                i++;
            }
        }

        if(count>=m) { 
            return true;
        }

        return false;
    }
};