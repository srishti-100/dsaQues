class Solution {
public:
    int minLights(vector<int>& lights) {
        /*
        int n = lights.size();
        vector<int> l(n,-1);

        //find what is illuminated
        for(int i = 0; i<n; i++){
            if(lights[i] > 0){
                int start = max(0,i- lights[i]);
                int end = min(n-1, i + lights[i]);

                for(int j = start; j<=end; j++){
                    l[j] = 1;
                }
                
            }
        }


        int count = 0;
        for(int i =0; i<n; i++){
            if(l[i] == -1) {
                count++;

                int pos = min(n - 1, i + 1);

                int start = max(0, pos - 1);
                int end = min(n - 1, pos + 1);

                for(int j = start; j <= end; j++) {
                    l[j] = 1;
                }

                i = end;
            }
        }

        return count;
        */

        int n = lights.size();

        // Step 1: Mark existing illuminated ranges
        vector<int> diff(n + 1, 0);

        for(int i = 0; i < n; i++) {
            if(lights[i] > 0) {
                int start = max(0, i - lights[i]);
                int end = min(n - 1, i + lights[i]);

                diff[start]++;
                diff[end + 1]--;
            }
        }

        // Step 2: Calculate visibility using prefix sum
        int sum = 0;
        vector<int> visible(n, 0);

        for(int i = 0; i < n; i++) {
            sum += diff[i];
            visible[i] = (sum > 0);
        }

        // Step 3: Greedy placement
        int count = 0;

        for(int i = 0; i < n; i++) {
            if(visible[i] == 0) {
                count++;

                // Place new bulb as far right as possible
                int pos = min(n - 1, i + 1);

                // Its coverage is [pos-1, pos+1]
                int end = min(n - 1, pos + 1);

                // Skip all covered positions
                i = end;
            }
        }

        return count;
    }
};