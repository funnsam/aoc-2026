#include <bits/stdc++.h>
using namespace std;

// #define int long long
#define ff first
#define ss second
#define int2 pair<int,int>

#define in_array(n,ar) do { for(int i=0;i<(n);i++) cin>>(ar)[i]; } while (0)

unordered_map<string, struct lazynode> lazy;
unordered_map<string, int2> pos;

struct lazynode {
    int rx, ry;
    string rel, bet1, bet2;
};

signed main() {
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);

    string from;
    while (cin>>from) {
        char dump[10];
        cin>>dump; // is
        char f;
        cin>>f;

        int x,y;
        string rel;
        string bet1, bet2;
        if (f == 'a') { // at
            cin>>dump;
            cin>>x>>dump[0]>>y;
            pos.insert({from, {x,y}});
        } else if (f == '+' || f=='-') { // relative
            cin>>x>>dump[0]>>y>>dump>>rel;
            if (f=='-') x*=-1;
        } else if (f == 'b') { // between
            cin>>dump>>bet1>>dump>>bet2;
        }

        if (rel.size() || bet1.size()) {
            lazy.insert({from, (struct lazynode){
                .rx = x,
                .ry = y,
                .rel = rel,
                .bet1 = bet1,
                .bet2 = bet2,
            }});
        }
    }

    bool changed = true;
    while (changed) {
        changed = false;

        for (auto l:lazy) {
            if (pos.find(l.ff) != pos.end()) {
                auto p = pos[l.ff];

                if (l.ss.rel.size()) {
                    if (pos.find(l.ss.rel) != pos.end()) continue;
                    pos.insert({l.ss.rel, {p.ff-l.ss.rx,p.ss-l.ss.ry}});
                    changed = true;
                } else {
                    bool bb1 = pos.find(l.ss.bet1) != pos.end();
                    bool bb2 = pos.find(l.ss.bet1) != pos.end();
                    if (bb1^bb2!=1) {
                        continue;
                    }

                    auto p1 = pos[bb1?l.ss.bet1:l.ss.bet2];
                    auto edit = bb1?l.ss.bet2:l.ss.bet1;
                    pos.insert({edit,{2*p.ff-p1.ff, 2*p.ss-p1.ss}});

                    changed = true;
                }
                continue;
            }

            if (l.ss.rel.size()) {
                if (pos.find(l.ss.rel) == pos.end()) continue;
                auto p = pos[l.ss.rel];
                pos.insert({l.ff, {p.ff+l.ss.rx, p.ss+l.ss.ry}});
            } else {
                if (pos.find(l.ss.bet1) == pos.end()) continue;
                if (pos.find(l.ss.bet2) == pos.end()) continue;
                auto p1 = pos[l.ss.bet1];
                auto p2 = pos[l.ss.bet2];
                pos.insert({l.ff, {(p1.ff+p2.ff)/2, (p1.ss+p2.ss)/2}});
            }
            changed = true;
        }
    }

    auto shovel = pos["SHOVEL"];
    auto x = pos["X"];
    printf("SHOVEL: %d,%d\n"
           "     X: %d,%d\n"
           "%d nodes solved\n",
        shovel.ff, shovel.ss,
        x.ff, x.ss,
        pos.size());
    return 0;
}
