#include <bits/stdc++.h>
using namespace std;

// #define int long long
#define ff first
#define ss second
#define int2 pair<int,int>

#define in_array(n,ar) do { for(int i=0;i<(n);i++) cin>>(ar)[i]; } while (0)

char forest[1000][1000];
int2 trees[1000000];
int tree_cnt;

signed main() {
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

    int width, height;
    for(height = 0; cin >> forest[height]; height++) {
        if (height == 0)
            width = strlen(forest[0]);

        for(int j = 0; j < width; j++) {
            if (forest[height][j] != '#') continue;

            trees[tree_cnt++] = {j, height};
        }
    }

    int ans=0;
    for (int i = 0; i < tree_cnt; i++) {
        for (int j = 0; j < tree_cnt; j++) {
            auto t1 = trees[i], t2 = trees[j];
            int rot = t2.ss - t1.ss, size = t2.ff - t1.ff;

            if (i == j || size <= 0 || rot < 0)
                continue;

            ans += (
                max(t1.ff, t2.ff) - rot < width &&
                min(t1.ff, t2.ff) - rot >= 0 &&
                max(t1.ss, t2.ss) + size < height &&
                forest[t1.ss + size][t1.ff - rot] == '#' &&
                forest[t2.ss + size][t2.ff - rot] == '#'
            );
        }
    }

    cout << ans << '\n';
    return 0;
}
