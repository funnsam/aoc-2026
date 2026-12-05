#include <bits/stdc++.h>
using namespace std;

// #define int long long
#define ff first
#define ss second
#define int2 pair<int,int>

#define in_array(n,ar) do { for(int i=0;i<(n);i++) cin>>(ar)[i]; } while (0)

int off[128];

signed main() {
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

    off['r']=0;
    off['o']=1;
    off['y']=2;
    off['g']=3;
    off['b']=4;
    off['v']=5;
    int pos=0;
    char c;
    while (cin>>c) {
        pos+=6-(pos-off[c]+6)%6;
    }

    cout<<pos<<'\n';
    return 0;
}
