#include <bits/stdc++.h>
using namespace std;

// #define int long long
#define ff first
#define ss second
#define int2 pair<int,int>

#define in_array(n,ar) do { for(int i=0;i<(n);i++) cin>>(ar)[i]; } while (0)

unordered_set<int> obtain;
string btns[100];
int btn_cnt;

int press(const string &btn, int disp) {
    if (btn[1] == '*') {
        return disp * (btn[2]-'0');
    } else if (btn[1] == '/') {
        return disp / (btn[2]-'0');
    } else if (btn[2] == '-') {
        int ret=0;
        int a=btn[1]-'0', b=btn[4]-'0';
        if (disp == 0) {
            return b;
        }

        for (int p=1;disp>0;disp/=10,p*=10) {
            int digit = disp%10;
            ret += (digit==a ? b : digit) * p;
        }
        return ret;
    } else if (btn[1] == 'o') {
        int ret=0;
        for (int p=1;disp>0;disp/=8,p*=10) {
            int digit = disp%8;
            ret += digit * p;
        }
        return ret;
    } else if (btn[1] == 'b') {
        return disp / 10;
    } else {
        return disp*10 + (btn[1]-'0');
    }
}

signed main() {
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

    // int disp=0;
    // while(cin>>btns[0]) {
    //     disp=press(btns[0],disp);
    //     cout<<disp<<endl;
    // }

    while (cin>>btns[btn_cnt]) btn_cnt++;

    for (int i=0;i<btn_cnt;i++) {
        int d1 = press(btns[i], 0);
        obtain.insert(d1);

        for (int j=0;j<btn_cnt;j++) {
            int d2 = press(btns[j], d1);
            obtain.insert(d2);

            for (int k=0;k<btn_cnt;k++) {
                int d3 = press(btns[k], d2);
                obtain.insert(d3);
            }
        }
    }

    int ans=0;
    for (int i:obtain) ans += i;

    cout<<ans<<'\n';
    return 0;
}
