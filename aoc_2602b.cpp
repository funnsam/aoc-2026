//! NOTE: use this by redirecting the output of this program to aoc_2602a

#include <bits/stdc++.h>
using namespace std;

// #define int long long
#define ff first
#define ss second
#define int2 pair<int,int>

#define in_array(n,ar) do { for(int i=0;i<(n);i++) cin>>(ar)[i]; } while (0)

int cnt[128];

signed main() {
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

    char c;
    while (cin>>c) {
        cnt[c]++;
    }

    cout
        << setw(cnt['r']) << setfill('r') << ""
        << setw(cnt['v']) << setfill('v') << ""
        << setw(cnt['b']) << setfill('b') << ""
        << setw(cnt['g']) << setfill('g') << ""
        << setw(cnt['y']) << setfill('y') << ""
        << setw(cnt['o']) << setfill('o') << ""
        << '\n';
    return 0;
}
