#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
#define input(v) for (auto &x : v) cin >> x
#define print(v) { for (auto x : v) cout << x << ' '; cout<<endl; }
#define input_pairVector(v, n) for (int i = 0; i < (n); ++i) cin >> (v)[i].first >> (v)[i].second;
#define vec(a,n) vector<int> a(n)
#define all(v) (v).begin(), (v).end()
#define pre_sum(a,b) vector<int> b(a.size()+1); b[0]=0; for(int i=0;i<a.size();i++) b[i+1]=a[i]+b[i];

// Loop Macros
#define f(i, s, e) for (int i = s; i < e; i++)
#define fle(i, s, e) for (int i = s; i <= e; i++)
#define fd(i, s, e) for (int i = s; i > e; i--)
#define fdge(i, s, e) for (int i = s; i >= e; i--)

// Debugging System
#ifndef ONLINE_JUDGE
#define debug(x) cerr << #x <<" "; _print(x); cerr << endl;
#else
#define debug(x)
#endif

void _print(int t) {cerr << t;}
void _print(string t) {cerr << t;}
void _print(char t) {cerr << t;}
void _print(double t) {cerr << t;}
void _print(bool t) {cerr << (t ? "true" : "false");}

template <class T, class V> void _print(pair <T, V> p);
template <class T> void _print(vector <T> v);
template <class T> void _print(set <T> v);
template <class T, class V> void _print(map <T, V> v);
template <class T, class V> void _print(pair <T, V> p) {cerr << "{"; _print(p.first); cerr << ","; _print(p.second); cerr << "}";}
template <class T> void _print(vector <T> v) {cerr << "[ "; for (T i : v) {_print(i); cerr << " ";} cerr << "]";}
template <class T> void _print(set <T> v) {cerr << "[ "; for (T i : v) {_print(i); cerr << " ";} cerr << "]";}
template <class T, class V> void _print(map <T, V> v) {cerr << "[ "; for (auto i : v) {_print(i); cerr << " ";} cerr << "]";}

bool compfa(pair<int,int>a,pair<int,int>b){ return a.first<b.first;}
bool compfd(pair<int,int>a,pair<int,int>b){ return a.first>b.first;}
bool compsa(pair<int,int>a,pair<int,int>b){ return a.second<b.second;}
bool compsd(pair<int,int>a,pair<int,int>b){ return a.second>b.second;}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;
    while (t--) {
        int n,k;
        cin>>n>>k;

        vector<int> visited(n,INT_MAX);
        queue<int> q;
        for(int i=0;i<k;i++){
            int u;cin>>u;
            u--;
            q.push(u);
            visited[u]=0;
        }

        vector<int> deg(n,0);
        vector<vector<int>> adj(n);
        for(int i=0;i<n-1;i++){
            int u,v;
            cin>>u>>v;
            u--;v--;
            adj[u].push_back(v);
            adj[v].push_back(u);

            deg[u]++;
            deg[v]++;
        }


        vector<int> goal;
        for(int i=1;i<n;i++){
            if(deg[i]==1) goal.push_back(i);
        }
        debug(goal)

        int cnt=0;
        while(!q.empty()){
            int s=q.size();
            cnt++;
            for(int i=0;i<s;i++){
                auto top=q.front();
                q.pop();

                for(auto it:adj[top]){
                    if(visited[it]>cnt){
                        visited[it]=cnt;
                        q.push(it);
                    }
                }
                // debug(visited)
            }
        }

        int strt_cnt=0;
        queue<int> bfs;
        bfs.push(0);
        vector<bool> strt_visited(n,false);
        strt_visited[0]=true;
        while(!bfs.empty()){
            int s=bfs.size();
            strt_cnt++;

            for(int i=0;i<s;i++){
                auto top=bfs.front();
                bfs.pop();

                for(auto it:adj[top]){
                    if(visited[it]>strt_cnt && !strt_visited[it]){
                        strt_visited[it]=true;
                        bfs.push(it);
                    }
                }
            }

        }



        bool cond=false;
        for(int i=0;i<(int)goal.size();i++){
            if(strt_visited[goal[i]]){
                cond=true;
                break;
            }
        }

        if(cond){
            cout<<"YES"<<endl;
        }
        else{
            cout<<"NO"<<endl;
        }
    }
    return 0;
}