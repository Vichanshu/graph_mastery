#include <bits/stdc++.h>
using namespace std;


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

bool isValid(int r, int c, vector<vector<char>> &grid){
    if(r<0 || r>=grid.size()) return false;
    if(c<0 || c>=grid[0].size()) return false;
    return true;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    // cin >> t;
    t=1;

    while (t--) {
        int n,m;
        cin>>n>>m;
        vector<vector<char>> grid(n,vector<char> (m));
        pair<int,int> start,end;
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                cin>>grid[i][j];
                if(grid[i][j]=='A') start={i,j};
                if(grid[i][j]=='B') end = {i,j};
            }
        }

        vector<vector< pair<int,int> >> visited(n,vector<pair<int,int> >(m, {-1,-1} ));
        queue<pair<int,int>> q;

        int dr[]={-1,0,1,0};
        int dc[]={0,-1,0,1};

        q.push(start);
        visited[start.first][start.second]={-2,-2};



        while(!q.empty()){
            auto top=q.front();
            q.pop();

            for(int i=0;i<4;i++){
                int new_r=top.first+dr[i];
                int new_c=top.second+dc[i];

                if(!isValid(new_r,new_c,grid)) continue;
                if(grid[new_r][new_c]!='#' && visited[new_r][new_c]==make_pair(-1,-1)){
                    visited[new_r][new_c]={top.first,top.second};
                    q.push({new_r,new_c});
                }
            }
        }

        if(visited[end.first][end.second]==make_pair(-1,-1)){
            cout<<"NO"<<endl;
        }
        else{
            pair<int,int> ptr=end;
            string s="";

            while(visited[ptr.first][ptr.second]!=make_pair(-2,-2)){
                auto prnt=visited[ptr.first][ptr.second];

                if(make_pair(prnt.first-ptr.first,prnt.second-ptr.second)==make_pair(-1,0)){
                    s+='D';
                }
                else if(make_pair(prnt.first-ptr.first,prnt.second-ptr.second)==make_pair(0,-1)){
                    s+='R';
                }
                else if(make_pair(prnt.first-ptr.first,prnt.second-ptr.second)==make_pair(1,0)){
                    s+='U';
                }
                else if(make_pair(prnt.first-ptr.first,prnt.second-ptr.second)==make_pair(0,1)){
                    s+='L';
                }

                ptr=prnt;
            }
            reverse(s.begin(),s.end());
            cout<<"YES"<<endl;
            cout<<s.size()<<endl;
            cout<<s<<endl;
        }



    }
    return 0;
}