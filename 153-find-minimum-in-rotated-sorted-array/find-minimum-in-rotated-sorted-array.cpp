class Solution {
public:
    int findMin(vector<int>& nums) { 
    // if left side sorted  then min element is in right side and if right side is sorted then min element is in left side.   so keep taking the unsorted paert and once the only last element is lef tit would be the minimum element.     
     

    if(nums.size()==1) { 
        return nums[0];
    }
    int mid;
    int moved = 0;
    int low = 0; 
    int high = nums.size()-1; 
    int l_c = 0;

    if(nums[low] < nums[high]) { 
        return nums[low];
    }
    
/*
    while(low<=high) { 
        mid = low + (high-low)/2; 

        if(low == high) { 
            moved = low; 
            
            break;
        }
 
        if(nums[mid] <= nums[low]) { 
            high = mid - 1;
            moved = mid;
            l_c= 1;

        }

        else if(nums[mid] >= nums[high]) { 
            low = mid + 1; 
            moved = mid; 
            l_c = 0;
        } 

        else { 
            if(l_c==0) { 
                moved++;
            }
            break;
        }


       

    } 
    */ 
    while(low < high) {
    mid = low + (high-low)/2;

    if(nums[mid] > nums[high]) {
        low = mid + 1;
    }
    else {
        high = mid;
    }
}

return nums[low]; 
    }

    
};