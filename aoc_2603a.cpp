#include <bits/stdc++.h>
using namespace std;

// #define int long long
#define ff first
#define ss second
#define int2 pair<int,int>

#define in_array(n,ar) do { for(int i=0;i<(n);i++) cin>>(ar)[i]; } while (0)

char forest[1000][1000];
int xtree[1000][1000], xtreelen[1000], ytree[1000][1000], ytreelen[1000];

signed main() {
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

    int width,height;
    for(height=0;cin>>forest[height];height++) {
        if (height == 0) width = strlen(forest[0]);

        for(int j=0;j<width;j++) {
            if (forest[height][j] != '#') continue;

            xtree[height][xtreelen[height]++] = j;
            ytree[j][ytreelen[j]++] = height;
        }
    }

    int ans=0;

    for (int i=0;i<height;i++) {
        for (int j=0;j<xtreelen[i];j++) {
            for (int k=j+1;k<xtreelen[i];k++) {
                int l=xtree[i][j], r=xtree[i][k];
                int s=r-l;
                ans+=(i+s<height&&y+s<height && forest[i+s][l]=='#' && forest[i+s][r]=='#');
            }
        }
    }

    cout<<ans<<'\n';
    return 0;
}
