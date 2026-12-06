// NOTE: this program outputs a wolfram alpha expression, first 2 elements of the result is the
// answer

#include <bits/stdc++.h>
using namespace std;

// #define int long long
#define ff first
#define ss second
#define int2 pair<int,int>

#define in_array(n,ar) do { for(int i=0;i<(n);i++) cin>>(ar)[i]; } while (0)

unordered_set<int> edges[3000];
char temp[100];
int dist[3000], size;
int grid[300][300];
int2 pos[3000];

void bfs_corner0(int start, int *corners) {
    int corner_i=1;
    dist[start]=1;

    queue<int> que;
    que.push(start);
    while (que.size()) {
        auto i = que.front();
        que.pop();

        for (int j=1;j<4;j++) {
            if (i==corners[j]) {
                if (corner_i==1) {
                    grid[0][size-1] = i;
                } else if (corner_i==2) {
                    grid[size-1][0] = i;
                } else {
                    grid[size-1][size-1] = i;
                }
                corner_i++;
            }
        }

        for (auto j : edges[i]) {
            if (!dist[j]) {
                que.push(j);
                dist[j] = dist[i]+1;
            }
        }
    }
}

void bfs(int start) {
    dist[start]=1;

    queue<int> que;
    que.push(start);
    while (que.size()) {
        auto i = que.front();
        que.pop();

        for (auto j : edges[i]) {
            if (!dist[j]) {
                que.push(j);
                dist[j] = dist[i]+1;
            }
        }
    }
}

void set_edges(int x,int y,int dx,int dy){
    int curr=grid[y][x];
    int min_n=0, min_v=INT_MAX;
    for(auto next:edges[curr]) {
        if(dist[next] < min_v) {
            min_n = next;
            min_v = dist[next];
        }
    }

    grid[y+dy][x+dx]=min_n;
}

signed main() {
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

    int a;
    char dump;
    int edge_cnt = 0;
    while (cin>>a>>dump>>temp) {
        int b=0;
        for (char c:temp) {
            if (c == ',' || c == 0) {
                edge_cnt++;
                edges[a].insert(b);
                edges[b].insert(a);
                b = 0;
            } else b = b*10 + (c-'0');
            if (!c) break;
        }
    }

    // edges = 2(size-1)^2 + 2(size-1)
    //       = 2size^2 - 4size + 2 + 2size - 2
    //       = 2size^2 - 2size
    //     0 = 2x^2 - 2x - edges
    size = (-2*(-2) + sqrt(2*2 + 4*2*edge_cnt)) / (2*2);

    int corners[4], corner_i=0;
    for (int i=1; i<=size*size; i++) {
        if (edges[i].size() == 2) {
            corners[corner_i++] = i;
        }
    }

    grid[0][0]=corners[0];
    bfs_corner0(corners[0], corners);

    for (int i=size-1;i>1;i--) {
        set_edges(i,0, -1,0);
        set_edges(0,i, 0,-1);
    }

    for (int y=1;y<size;y++) {
        for (int x=1;x<size;x++) {
            int l=grid[y][x-1], u=grid[y-1][x];
            for (auto e:edges[l]) {
                if (edges[u].find(e) == edges[u].end()) continue;
                if (e != grid[y-1][x-1]) {
                    grid[y][x] = e;
                    break;
                }
            }
        }
    }

    for (int y=0;y<size;y++) {
        for (int x=0;x<size;x++) {
            pos[grid[y][x]]={x,y};
        }
    }

    auto p1=pos[1];
    auto p2=pos[2];
    auto p3=pos[3];
    auto p4=pos[2026];

    // A(47,30); B(29,59); C(56,35)
    printf(
        "({{47,29,56},{30,59,35},{1,1,1}} . {{%d,%d,%d},{%d,%d,%d},{1,1,1}}^(-1)) . ({%d,%d,1})\n",
        p1.ff, p2.ff, p3.ff,
        p1.ss, p2.ss, p3.ss,
        p4.ff, p4.ss
    );
    return 0;
}
