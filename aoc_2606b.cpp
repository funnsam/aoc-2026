#include <bits/stdc++.h>
using namespace std;

// #define int long long
#define ff first
#define ss second
#define int2 pair<int,int>

#define in_array(n,ar) do { for(int i=0;i<(n);i++) cin>>(ar)[i]; } while (0)

int grid[2000][2000];
unordered_set<int> edges[3000];
char temp[1000];
int dist[3][3000], size;

void bfs_corner0(int start, int *dist, int *corners) {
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

void bfs(int start, int *dist) {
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

// void discover(int x,int y,int dx,int dy){
//     int curr=grid[y][x];
//     int min_n, min_v=INT_MAX;
//     for(auto next:edges[curr]) {
//         if(dist[edges[next]] < min_v) {
//             min_n = next;
//         }
//     }
//     grid[y+dy][x+dx]=min_n;
// }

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
    bfs_corner0(corners[0], dist[0], corners);
    bfs(grid[0][size-1], dist[1]);
    // bfs(grid[size-1][0], dist[2]);

    // for (int i=size-1;i>1;i--) {
    //     discover(0,i, 0,-1);
    //     discover(i,0, -1,0);
    //     discover(size-1,i, 0,-1);
    //     discover(i,size-1, -1,0);
    // }

    for (int i=1;i<=size*size;i++) {
        if (dist[0][i] == size && dist[0][i] == dist[1][i]) {
            cout<<i<<'\n';
        }
    }
    return 0;
}
