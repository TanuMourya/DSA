
class Cashier {
public:
    int n, discount, cnt;
    unordered_map<int, int> mp;

    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        cnt = 0;

        for(int i = 0; i < products.size(); i++) {
            mp[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        cnt++;
        double sum = 0;

        for(int i = 0; i < product.size(); i++) {
            sum += mp[product[i]] * amount[i];
        }

        if(cnt % n == 0) {
            sum = sum - (sum * discount / 100.0);
        }

        return sum;
    }
};
