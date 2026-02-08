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
        uint32_t ans = hash<string>{}(to_string(hash<int>{}(_seed)) + s);
        return ans;
    }
};

class HyperLogLoger {
private:
    vector<HashFuncGen> hasher;
    unordered_set<string> _real_uniq;
    vector<vector<uint8_t>> _subs;
    int _b, _m, _realm;

    void fix_reg() {
        for(int j = 0; j < _realm; ++j) {
            vector<uint8_t> smooth = _subs[j];
            for(int i = 1; i < _m - 1; ++i) {
                vector<uint8_t> fix = {_subs[j][i - 1], _subs[j][i], _subs[j][i + 1]};
                sort(fix.begin(), fix.end());
                smooth[i] = fix[1];
            }
            _subs[j] = smooth;
        }
    }

    uint8_t GetMaxBit(uint32_t q) {
        int cur = 1, ans = 32 - _b, final_ans;
        for(int i = 0; i < 32 - _b; ++i) {
            if(q & cur) {
                final_ans = ans;
            }
            ans--;
            cur *= 2;
        }
        return final_ans;
    } 
public:
    HyperLogLoger(int b = 3, int realm = 1) : _realm(realm), _b(b), _m(1 << b), _subs(realm) {
        for(int i = 0; i < realm; ++i) {
            _subs[i].resize((1 << _b), 0);
        }
        hasher.resize(realm);
        for(int i = 0; i < realm; ++i) {
            hasher[i] = HashFuncGen(rnd());
        }
    }
    pair<long double, long double> GetAnswer() {
        long double final_ans = 0;
        for(int j = 0; j < _realm; ++j) {
            long double ans1 = 0, one = 1;
            for(int i = 0; i  < _m; ++i) {
                ans1 += one / (1 << (_subs[j][i]));
            }
            final_ans +=  (one / ans1);
        }
        return {_m * _m * (0.7213 / (1.0 + (1.079 / (double)_m))) * final_ans / _realm, _real_uniq.size()};
    }

    void AddStr(string &s) {
        _real_uniq.insert(s);
        for(int j = 0; j < _realm; ++j) {
            uint32_t for_parce = hasher[j].CustomHash(s);
            _subs[j][(for_parce >> (32 - _b))] = max(_subs[j][(for_parce >> (32 - _b))], GetMaxBit(for_parce));
        }
    }
};

int main() {
    RandomStreamGen b;
    vector<string> stream = b.GenStream(100000);
    double ans_N_t = 0, ans_norm = 0;
    int seed_for_bc = rnd();
    double dispercion = 0;
    for(int bc = 0; bc < 1; ++bc) {
        HyperLogLoger a(12, 12);
        double max_error = 0;
        for(int i = 0; i < stream.size(); ++i) {
            a.AddStr(stream[i]);
            if(i > 10000 && i % 1000 == 0) {
                auto ans = a.GetAnswer();
                max_error = max(max_error, (double)(abs(ans.first - ans.second) / ans.second));
            }
        }
        ans_N_t += a.GetAnswer().first;
        ans_norm = a.GetAnswer().second;
        auto ans1 = a.GetAnswer();
        dispercion += (ans_N_t / (bc + 1) - ans1.first) * (ans_N_t / (bc + 1) - ans1.first);
        cout << ans_N_t / (bc + 1) << ' ' << ans_norm << ' ' << sqrt(dispercion / (bc + 1)) << '\n';
        //cout << fixed << setprecision(10) << bc + 1 << ": " << sqrt(dispercion / (bc + 1)) << '\n';
        //cout << ans1.first << ' ' << ans_N_t / (bc + 1) << ' ' << ans_norm << '\n';
        //cout << "Max error " << bc << ": " << 100 * max_error << "%\n";
    }
    //cout << fixed << setprecision(10) << 100 << ": " << sqrt(dispercion / 100) << '\n';
    return 0;
}