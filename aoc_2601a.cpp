#include <bits/stdc++.h>
using namespace std;

#define ff first
#define ss second
#define int2 pair<int,int>
// #define int long long

int2 freq[1003];

signed main() {
    // ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

    for(int i=0;i<=1000;i++) freq[i].ss=i;

    int x;
    while (cin>>x) {
        freq[x].ff++;
    }

    sort(freq,freq+1000);
    cout<<(freq[999].ss*freq[998].ss*freq[997].ss)<<'\n';

    return 0;
}
