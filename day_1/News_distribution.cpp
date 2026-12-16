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

int dfs(int node,vector<vector<int>> &adj,vector<bool> &visited,vector<int> &components){

    stack<int> st;
    st.push(node);
    visited[node]=true;


    while(!st.empty()){
        auto top=st.top();
        st.pop();
        components.push_back(top);

        for(auto it:adj[top]){
            if(!visited[it]){
                visited[it]=true;
                st.push(it);
            }
        }
    }

    return (int)components.size();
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

        vector<vector<int>> adj(n+1);
        for(int i=0;i<m;i++){
            int first=-1;
            int s;cin>>s;
            for(int j=0;j<s;j++){
                int k;cin>>k;
                if(first==-1){
                    first=k;
                }
                else{
                    adj[first].push_back(k);
                    adj[k].push_back(first);
                }
            }
        }
        // cerr<<adj.size()<<endl;
        // debug(adj)

        vector<bool> visited(n+1,false);
        vector<int> ans(n+1,0);

        for(int i=1;i<=n;i++){
            if(!visited[i]){
                vector<int> components;

                int s=dfs(i,adj,visited,components);
                // cerr<<"dfs started with "<<i<<endl;
                // debug(components)

                for(int j=0;j<(int)components.size();j++){
                    ans[components[j]]=s;
                }
            }
        }


        for(int i=1;i<=n;i++){
            cout<<ans[i]<<" ";
        }

    }
    return 0;
}