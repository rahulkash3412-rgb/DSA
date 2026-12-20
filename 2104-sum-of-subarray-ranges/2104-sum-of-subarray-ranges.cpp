class Solution {
public:
   // Calculate sum of minimums of all subarrays
    long long subMin(vector<int> arr) {
        int n = arr.size();

        // Find Next Smaller Element and Previous Smaller Element
        vector<int> nse = findNSE(arr);
        vector<int> pse = findPSE(arr);

        long long total = 0;

        for (int i = 0; i < n; i++) {

            // Number of choices to extend towards left
            int left = i - pse[i];

            // Number of choices to extend towards right
            int right = nse[i] - i;

            // Number of subarrays where arr[i] is the minimum
            // Contribution = left * right * arr[i]
            total = total + (left * right * 1LL * arr[i]);
        }
        return total;
    }

    // Find Next Smaller Element (NSE) index
    vector<int> findNSE(vector<int> arr) {
        int n = arr.size();
        stack<int> st;
        vector<int> nse(n);

        // Traverse from right to left
        for (int i = n - 1; i >= 0; i--) {

            // Remove elements greater than or equal to current element
            while (!st.empty() && arr[st.top()] >= arr[i])
                st.pop();

            // If stack is empty, no smaller element exists on right
            nse[i] = st.empty() ? n : st.top();

            // Push current index
            st.push(i);
        }
        return nse;
    }

    // Find Next Greater Element (NGE) index
    vector<int> findNGE(vector<int> arr) {
        int n = arr.size();
        stack<int> st;
        vector<int> nge(n);

        // Traverse from right to left
        for (int i = n - 1; i >= 0; i--) {

            // Remove elements smaller than or equal to current element
            while (!st.empty() && arr[st.top()] <= arr[i])
                st.pop();

            // If stack is empty, no greater element exists on right
            nge[i] = st.empty() ? n : st.top();

            // Push current index
            st.push(i);
        }
        return nge;
    }

    // Find Previous Smaller Element (PSE) index
    vector<int> findPSE(vector<int> arr) {
        int n = arr.size();
        stack<int> st;
        vector<int> pse(n);

        // Traverse from left to right
        for (int i = 0; i < n; i++) {

            // Remove elements strictly greater than current element
            while (!st.empty() && arr[st.top()] > arr[i])
                st.pop();

            // If stack is empty, no smaller or equal element exists on left
            pse[i] = st.empty() ? -1 : st.top();

            // Push current index
            st.push(i);
        }
        return pse;
    }

    // Find Previous Greater Element (PGE) index
    vector<int> findPGE(vector<int> arr) {
        int n = arr.size();
        stack<int> st;
        vector<int> pge(n);

        // Traverse from left to right
        for (int i = 0; i < n; i++) {

            // Remove elements strictly smaller than current element
            while (!st.empty() && arr[st.top()] < arr[i])
                st.pop();

            // If stack is empty, no greater or equal element exists on left
            pge[i] = st.empty() ? -1 : st.top();

            // Push current index
            st.push(i);
        }
        return pge;
    }

    // Calculate sum of maximums of all subarrays
    long long subMax(vector<int> arr) {
        int n = arr.size();

        // Find Next Greater Element and Previous Greater Element
        vector<int> nge = findNGE(arr);
        vector<int> pge = findPGE(arr);

        long long total = 0;

        for (int i = 0; i < n; i++) {

            // Number of choices to extend towards left
            int left = i - pge[i];

            // Number of choices to extend towards right
            int right = nge[i] - i;

            // Number of subarrays where arr[i] is the maximum
            // Contribution = left * right * arr[i]
            total = total + (left * right * 1LL * arr[i]);
        }
        return total;
    }

    // Subarray Range = Sum of maximums - Sum of minimums
    long long subArrayRanges(vector<int>& nums) {
        return subMax(nums) - subMin(nums);
    }
};