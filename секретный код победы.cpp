#include<bits/stdc++.h>
#include<time.h>
using namespace std;

mt19937 rnd(time(0));

class RandomStreamGen {
private:
    mt19937 _rnd;
    string _symbols;
    int _len;
public:
    RandomStreamGen(int seed = 1264798126, string alpabet = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-") : _rnd(seed), _symbols(alpabet) {
        _len = _symbols.size();
    }

    string GenString() {
        string ans = "";
        int size = _rnd() % 29 + 2;
        for(int i = 0; i < size; ++i) {
            ans += _symbols[_rnd() % _len];
        }
        return ans;
    }

    vector<string> GenStream(int size = 100) {
        vector<string> stream;
        for(int i = 0; i < size; ++i) {
            stream.push_back(GenString());
        }
        return stream;
    }
};

class HashFuncGen {
private:
    int _seed;
public:
    HashFuncGen(int seed = 67) : _seed(seed) {}
    uint32_t CustomHash(string &s) {
        uint32_t ans = hash<string>{}(s) * _seed;
        return ans;
    }
};

class HyperLogLoger {
private:
    HashFuncGen hasher;
    unordered_set<string> _real_uniq;
    vector<uint8_t> _subs;
    int _b, _m;

    uint8_t GetMaxBit(uint32_t q) {
        q = (q << _b);
        int cnt = 1, cur_step = 31;
        if(q == 0) {
            return 32;
        }
        while(!(q >> cur_step)) {
            cnt++;
            cur_step--;
        }
        return cnt;
    } 
public:
    HyperLogLoger(int b = 3, int seed = 67) : _b(b), _m(1 << b), _subs((1 << b), 0), hasher(seed) {}
    pair<long double, long double> GetAnswer() {
        long double ans1 = 0, one = 1;
        for(int i = 0; i  < _m; ++i) {
            ans1 += one / (1 << (_subs[i]));
        }
        return {_m * _m * (0.7213 / (1.0 + (1.079 / (double)_m))) / ans1, _real_uniq.size()};
    }

    void AddStr(string &s) {
        _real_uniq.insert(s);
        uint32_t for_parce = hasher.CustomHash(s);
        _subs[(for_parce >> (32 - _b))] = max(_subs[(for_parce >> (32 - _b))], GetMaxBit(for_parce));
    }
};

int main() {
    RandomStreamGen b;
    vector<string> stream = b.GenStream(100000);
    //std::ofstream outFile("ans.txt");
    double ans_N_t = 0, ans_norm = 0;
    int seed_for_bc = rnd();
    double dispercion = 0;
    for(int bc = 0; bc < 200; ++bc) {
        HyperLogLoger a(12, rnd());
        double max_error = 0;
        for(int i = 0; i < stream.size(); ++i) {
            a.AddStr(stream[i]);
            if(i > 10000 && i % 1000 == 0) {
                auto ans = a.GetAnswer();
                //outFile << ans.first << ' ' << ans.second << '\n';
                //cout << "Error: " << abs(ans.first - ans.second) / ans.second * 100 << "%\n";
                max_error = max(max_error, (double)(abs(ans.first - ans.second) / ans.second));
            }
        }
        ans_N_t += a.GetAnswer().first;
        ans_norm = a.GetAnswer().second;
        auto ans1 = a.GetAnswer();
        dispercion += (ans_N_t / (bc + 1) - ans1.first) * (ans_N_t / (bc + 1) - ans1.first);
        //cout << fixed << setprecision(10) << bc + 1 << ": " << sqrt(dispercion / (bc + 1)) << '\n';
        //cout << (ans_N_t / (bc + 1)) << ' ' << ans_norm << '\n';
        //cout << "Max error with subthread " << bc << ": " << 100 * max_error << "% " << "Expected error: " << 1.3 / sqrt((double)(1 << bc)) * 100 << "%\n";
    }
    //cout << (ans_N_t / 100) << ' ' << ans_norm << '\n';
    //cout << "Final error: " << 100 * abs((ans_N_t / 100) - ans_norm) / ans_norm << '%';
    return 0;
}