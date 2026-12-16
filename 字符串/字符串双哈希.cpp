#include<bits/stdc++.h>
using namespace std;
using ll = long long;

// 双哈希: 即利用两套随机数base+大质数取模的哈希运算
// 增大hack的难度, 除非提前知道随机数base否则几乎不存在离线hack构造
// 相比普通自然溢出的字符串哈希, 安全性更高

const int MAXN = 2e5;
random_device rd;
const ll M1 = 1e9 + 7, M2 = 1e9 + 9;
ll B1, B2;
ll pw1[MAXN + 1];
ll pw2[MAXN + 1];

class HASH {
private:
    string t;
    int n;
    ll hs1[MAXN + 1];
    ll hs2[MAXN + 1];
public:
    ll value(char c) {
        return (unsigned char)c + 1;
    }
    void build(string s) {
        n = s.size();
        t = s;
        s = ' ' + s;
        hs1[0] = hs2[0] = 0;
        for (int i = 1;i <= n;i++) {
            hs1[i] = (hs1[i - 1] * B1 + value(s[i])) % M1;
            hs2[i] = (hs2[i - 1] * B2 + value(s[i])) % M2;
        }
    }

    array<ll, 2> query(int l, int r) {
        ll x = (hs1[r] - hs1[l - 1] * pw1[r - l + 1] % M1 + M1) % M1;
        ll y = (hs2[r] - hs2[l - 1] * pw2[r - l + 1] % M2 + M2) % M2;
        return { x, y };
    }

    array<ll, 2>all() {
        return { hs1[n],hs2[n] };
    }

};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    uniform_int_distribution<ll>dist1(256, M1 - 2);
    uniform_int_distribution<ll>dist2(256, M2 - 2);
    B1 = dist1(rd);
    B2 = dist2(rd);
    while (B2 == B1)B2 = dist2(rd);
    pw1[0] = pw2[0] = 1;
    for (int i = 1;i <= MAXN;i++) {
        pw1[i] = pw1[i - 1] * B1 % M1;
        pw2[i] = pw2[i - 1] * B2 % M2;
    }
    return 0;
}
