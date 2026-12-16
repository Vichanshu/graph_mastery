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

const int MOD=1e9+7;

int power(int a, int b) {
    int res = 1;

    while (b--) {
        res = (res * a) % MOD;
    }

    return res;
}

int dfs(int node,vector<vector<int>> &adj,vector<bool> &visited){

    stack <int> st;
    st.push(node);
    visited[node]=true;
    int sz=0;

    while(!st.empty()){
        auto top=st.top();
        st.pop();
        sz++;

        for(auto it:adj[top]){
            if(!visited[it]){
                visited[it]=true;
                st.push(it);
            }
        }
    }
    return sz;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    // cin >> t;
    t=1;
    while (t--) {
        int n,k;
        cin>>n>>k;
        vector<vector<int>> adj(n);

        for(int i=0;i<n-1;i++){
            int u,v,x;
            cin>>u>>v>>x;
            u--;
            v--;
            if(x==0){
                adj[u].push_back(v);
                adj[v].push_back(u);
            }
        }

        vector<bool> visited(n,false);

        int total=0;

        for(int i=0;i<n;i++){
            if(!visited[i]){
                int s=dfs(i,adj,visited);
                total=(total+power(s,k))%MOD;
            }
        }


        cout<<(power(n,k)-total+MOD)%MOD<<endl;

    }
    return 0;
}