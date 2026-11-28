
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        // Step 1: Find maximum factor
        int mx = 0;
        int minPrice = INT_MAX;

        for (auto &x : items) {
            mx = max(mx, x[0]);
            minPrice = min(minPrice, x[1]);
        }

        // Step 2: Frequency of each factor
        vector<int> freq(mx + 1, 0);

        for (auto &x : items) {
            freq[x[0]]++;
        }

        // Step 3: Calculate gain for every factor
        vector<int> gain(mx + 1, 0);

        for (int i = 1; i <= mx; i++) {
            int cnt = 0;

            for (int j = i; j <= mx; j += i) {
                cnt += freq[j];
            }

            gain[i] = cnt - 1;
        }

        // Step 4: Sort items by price
        sort(items.begin(), items.end(),
             [](vector<int>& a, vector<int>& b) {
                 return a[1] < b[1];
             });

        long long ans = 0;
        long long rem = budget;

        // Step 5: Buy items with free-item bonuses
        for (auto &x : items) {
            int factor = x[0];
            int price = x[1];

            // No longer beneficial to get bonus items
            if (price >= 2LL * minPrice)
                break;

            if (gain[factor] == 0)
                continue;

            // Number of bonus purchases possible
            long long take = min(
                (long long)gain[factor],
                rem / price
            );

            ans += 2 * take;
            rem -= take * price;
        }

        // Step 6: Spend remaining budget on cheapest item
        ans += rem / minPrice;

        return (int)ans;
    }
};
