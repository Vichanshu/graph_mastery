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
vector<pair<int,int>> paths;
void dfs(vector<vector<char>> &grid,vector<vector<bool>> &visited,int r,int c){
    visited[r][c]=true;
    paths.push_back({r,c});

    int dr[]={-1,0,1,0};
    int dc[]={0,-1,0,1};

    for(int i=0;i<4;i++){
        int new_r=r+dr[i];
        int new_c=c+dc[i];
        if(!isValid(new_r,new_c,grid)) continue;
        if(grid[new_r][new_c]=='.' && visited[new_r][new_c]==false){
            dfs(grid,visited,new_r,new_c);
        }
    }
}


signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    // cin >> t;
    t=1;
    while (t--) {
        int n,m,k;
        cin>>n>>m>>k;
        vector<vector<char>> grid(n,vector<char> (m));
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                cin>>grid[i][j];
            }
        }

        vector<vector<bool>> visited(n,vector<bool>(m,false));
        bool cond=false;
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(grid[i][j]=='.'){
                    dfs(grid,visited,i,j);
                    cond=true;
                }
                if(cond) break;
            }
            if(cond) break;
        }



        for(int i=paths.size()-1;i>=paths.size()-k;i--){
            grid[paths[i].first][paths[i].second]='X';
        }
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                cout<<grid[i][j];
            }
            cout<<endl;
        }
        // for(auto it:paths){
        //     cerr<<'{'<<" "<<it.first<<" "<<it.second<<" "<<'}'<<endl;
        // }


    }
    return 0;
}