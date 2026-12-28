class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {

        vector<int> result;

        int l =0;
        int r = nums.size()-1;
        int min = bsmallest(nums,target); 
        if(min==-1 || nums[min]!=target) { 
            result.push_back(-1);
        }
        else { 
            result.push_back(min);
        }
        int max = bslargest(nums,target);
        if(max == -1 || nums[max]!=target) { 
            result.push_back(-1);
        }
        else { 
            result .push_back(max);
        }

        return result;
 

        }

        
       
        
    


    int bsmallest(vector<int>& nums, int target) { 
        if(nums.empty()) return -1;
        int min = -1;
        int low = 0;
        int high = nums.size()-1;


        while(low<high) { 
            int mid = (low+high)/2; 
            if(nums[low] == target) {
             min = low;
}
            if(nums[mid]>=target) { 
               
                high = mid;
            }
            else { 
                low = mid+1;
            }
            
        
        } 
        if(nums[low]==target) { 
            min = low;
        }

        return min;

        


    

        
    } 
    int bslargest(vector<int>& nums, int target) { 
        int max = -1;
        int low =0;
        int high = nums.size()-1;


        while(low<=high) { 
            int mid = (low+high)/2;
            if(nums[mid]<=target) { 
                max = mid;
                low = mid+1;
            }
            else { 
                high = mid-1;
            }
            
        
        } 

        return max;

        


    

        
    } 


  
};