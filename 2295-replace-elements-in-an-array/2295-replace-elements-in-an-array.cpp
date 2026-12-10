class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int,int> mp;
        int n = nums.size();
        for(int i =0; i<n; i++){
            mp[nums[i]] = i;
        }

        for(int i =0; i<operations.size(); i++){
            int v1 = operations[i][0];
            int v2 = operations[i][1];

            int idx = mp[v1];
            nums[idx] = v2;
            mp.erase(v1);
            mp[v2] = idx;
        }
        return nums;
    }
};