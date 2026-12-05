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

bool cmp(int2 a, int2 b) {
    return ((int2){a.ss,a.ff}) < ((int2){b.ss,b.ff});
}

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
    sort(trees, trees + tree_cnt, cmp);

    int ans=0;
    for (int i = 0; i < tree_cnt; i++) {
        for (int j = i + 1; j < tree_cnt; j++) {
            auto t1 = trees[i], t2 = trees[j];
            if (t1.ss != t2.ss)
                break;

            int size = t2.ff - t1.ff, y = t1.ss + size;
            ans += (y < height && forest[y][t1.ff] == '#' && forest[y][t2.ff] == '#');
        }
    }

    cout << ans << '\n';
    return 0;
}
