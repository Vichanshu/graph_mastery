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

bool isValid(int r,int c,vector<vector<char>> &grid){
    if(r<0 || r>=grid.size()) return false;
    if(c<0 || c>=grid[0].size()) return false;
    return true;
}


void bfs(pair<int,int> coord,vector<vector<char>> &grid,vector<vector<bool>> &visited){
    queue<pair<int,int>> q;
    int dr[]={-1,0,1,0};
    int dc[]={0,-1,0,1};

    visited[coord.first][coord.second]=true;
    q.push(coord);

    if(grid[coord.first][coord.second]=='#') return ;


    while(!q.empty()){
        auto top=q.front();
        q.pop();

        for(int i=0;i<4;i++){
            int new_r=top.first+dr[i];
            int new_c=top.second+dc[i];

            if(!isValid(new_r,new_c,grid)) continue;

            if(grid[new_r][new_c]!='#' && !visited[new_r][new_c]){
                visited[new_r][new_c]=true;
                q.push({new_r,new_c});
            }
        }

    }



}


signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;
    while (t--) {
        int n,m;
        cin>>n>>m;

        vector<vector<char>> grid(n,vector<char> (m));
        vector<pair<int,int>> bad,good;

        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                cin>>grid[i][j];
                if(grid[i][j]=='B'){
                    bad.push_back({i,j});
                }
                if(grid[i][j]=='G'){
                    good.push_back({i,j});
                }
            }
        }


        // debug(bad)

        int dr[]={-1,0,1,0};
        int dc[]={0,-1,0,1};


        bool atLast=false;

        for(int i=0;i<(int)bad.size();i++){
            auto coord=bad[i];
            if(coord==make_pair(n-1,m-1)) atLast=true;

            for(int j=0;j<4;j++){
                int new_r=coord.first+dr[j];
                int new_c=coord.second+dc[j];

                // cerr<<new_r<<" "<<new_c<<endl;

                if(!isValid(new_r,new_c,grid)) continue;

                grid[new_r][new_c]='#';
            }
        }


        bool cond=true;
        vector<vector<bool>> visited(n,vector<bool> (m,false));
        // cout<<"NOT BROKEN till here"<<endl;
        bfs(make_pair(n-1,m-1),grid,visited);

        for(int i=0;i<(int)good.size();i++){
            if(grid[good[i].first][good[i].second]=='#' || !visited[good[i].first][good[i].second]){
                cond=false;
                break;
            }
        }
        // cerr<<atLast<<endl;
        if(atLast || !cond){
            cout<<"NO"<<endl;
        }
        else{
            cout<<"YES"<<endl;
        }

    }
    return 0;
}