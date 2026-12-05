// NOTE: for part b do:
// tr -d '\n' < aoc_2604.txt | ./aoc_2604a

#include <bits/stdc++.h>
using namespace std;

// #define int long long
#define ff first
#define ss second
#define int2 pair<int,int>

#define in_array(n,ar) do { for(int i=0;i<(n);i++) cin>>(ar)[i]; } while (0)

char seq[1000];

signed main() {
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

    int ans = 0;

    string s;
    while (cin>>s) {
        int seq_len;
        for (int i=1;i<=s.size();i++) {
            for (int j=0;j<i;j++)
                seq[j] = s[j];

            for (int j=0;j<s.size();j++) {
                int sj = j % i;
                if (seq[sj] == '?') {
                    seq[sj] = s[j];
                    continue;
                }
                if (s[j] != '?' && s[j] != seq[sj])
                    goto fail;
            }

            seq_len = i;
            break;
fail: 0;
        }

        ans += seq_len;
    }

    cout << ans << '\n';
    return 0;
}
