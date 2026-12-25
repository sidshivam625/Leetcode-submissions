class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {  

        vector<int> ans;
        int n = nums.size(); 
        
        priority_queue<pair<int,int>> maxheap; 
        for(int i=0; i<k;i++) { 
            maxheap.push({nums[i],i}); 
        } 
        ans.push_back(maxheap.top().first); 

        if(nums.size()==k) { 
            return ans;
        }

       

        for(int i = 1; i <= n-k; i++) {

            int incoming = i + k - 1;
            maxheap.push({nums[incoming], incoming});

            while (maxheap.top().second < i) {
                  maxheap.pop(); 
            }
    



            
            ans.push_back(maxheap.top().first);

        }

        return ans;

        
    }
};