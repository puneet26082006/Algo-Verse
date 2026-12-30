#include <bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp> -->
using namespace std;
// using namespace __gnu_pbds;
typedef long long ll;
typedef unsigned long long ull;
typedef long double lld;
ll expo(ll a, ll b, ll mod) {ll res = 1; while (b > 0) {if (b & 1)res = (res * a) % mod; a = (a * a) % mod; b = b >> 1;} return res;}
ll mminvprime(ll a, ll b) {return expo(a, b - 2, b);}
ll mod_mul(ll a, ll b, ll m) {a = a % m; b = b % m; return (((a * b) % m) + m) % m;}
ll mod_sub(ll a, ll b, ll m) {a = a % m; b = b % m; return (((a - b) % m) + m) % m;}
ll mod_div(ll a, ll b, ll m) {a = a % m; b = b % m; return (mod_mul(a, mminvprime(b, m), m) + m) % m;}  //only for prime m
#define fr(i,n) for (ll i=0;i<n;i++)
#define pb push_back
#define sz(x) (int)x.size()
#define ff first
#define ss second
#define all(v) v.begin(), v.end()
// typedef tree<long long, null_type, less_equal<long long>, rb_tree_tag, tree_order_statistics_node_update> pbds; // find_by_order, order_of_key
#define fastio() ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL)
#ifndef ONLINE_JUDGE
#define debug(x) cerr << #x <<" "; _print(x); cerr << endl;
#else
#define debug(x)
#endif
void _print(ll t) {cerr << t;}
void _print(int t) {cerr << t;}
void _print(string t) {cerr << t;}
void _print(char t) {cerr << t;}
void _print(lld t) {cerr << t;}
void _print(double t) {cerr << t;}
void _print(ull t) {cerr << t;}

/*
**************************************************************************************************
**************************************************************************************************


                    ***        **************
                    ***        **************
                    ***  ***   ***   ***
                    ***  ***   ***   ***
                    ***        ***
                    *************************
                    *************************
                               ***        ***
                         ***   ***   ***  ***
                         ***   ***   ***  ***
                    **************        ***
                    **************        ***

**************************************************************************************************
**************************************************************************************************
*/
template <class T, class V> void _print(pair <T, V> p);
template <class T> void _print(vector <T> v);
template <class T> void _print(set <T> v);
template <class T, class V> void _print(map <T, V> v);
template <class T> void _print(multiset <T> v);
template <class T, class V> void _print(pair <T, V> p) {cerr << "{"; _print(p.ff); cerr << ","; _print(p.ss); cerr << "}";}
template <class T> void _print(vector <T> v) {cerr << "[ "; for (T i : v) {_print(i); cerr << " ";} cerr << "]";}
template <class T> void _print(set <T> v) {cerr << "[ "; for (T i : v) {_print(i); cerr << " ";} cerr << "]";}
template <class T> void _print(multiset <T> v) {cerr << "[ "; for (T i : v) {_print(i); cerr << " ";} cerr << "]";}
template <class T, class V> void _print(map <T, V> v) {cerr << "[ "; for (auto i : v) {_print(i); cerr << " ";} cerr << "]";}
template <class T, class V> void _print(unordered_map <T, V> v) {cerr << "[ "; for (auto i : v) {_print(i); cerr << " ";} cerr << "]";}
#pragma GCC optimize("unroll-loops,O3,Ofast") //even 10^8+ also works with this
#pragma GCC target("avx2,avx,fma,bmi,bmi2,lzcnt,popcnt")

int knightx[8] = { -1, -2, -2, -1, 1, 2, 2, 1};
int knighty[8] = { -2, -1, 1, 2, 2, 1, -1, -2};



// Without Transition Optimisation...

// void solve() {
//     int h, w ;
//     cin>> h >> w ;

//     int mod = 1e9 + 7 ;

//     vector<string> a(h) ;
//     for(int i = 0 ; i < h ; i++){
//         cin>> a[i] ;
//     }

//     vector<vector<int>> dp(h, vector<int>(w, 0)) ;
//     if (a[0][0] == '#' || a[h - 1][w - 1] == '#') {
//         cout << 0 <<endl ;
//         return;
//     }

//     dp[h - 1][w - 1] = 1 ;

//     for(int i = h - 1 ; i >= 0 ; i--){
//         for(int j = w - 1 ; j >= 0 ; j--){
//             if(i == h - 1 && j == w - 1) continue ;
//             if(a[i][j] == '#') {
//                 dp[i][j] = 0 ;
//                 continue ;
//             }

//             int sum = 0 ;
//             for(int k = 1 ; j + k < w ; k++){
//                 if(a[i][ j + k] == '#') break ;
//                 sum = (sum + dp[i][j + k]) % mod ;
//             }

//             for(int k = 1 ; i + k < h ; k++){
//                 if(a[i + k][j] == '#') break ;
//                 sum = (sum + dp[i + k][j]) % mod ;
//             }

//             for(int k = 1 ; i + k < h && j + k < w ; k++){
//                 if(a[i + k][ j + k] == '#') break ;
//                 sum = (sum + dp[i + k][j + k]) % mod ;
//             }

//             dp[i][j] = sum ;
//         }
//     }

//     cout<< dp[0][0] <<endl ;

// }



// transiton optimisation 
void solve() {
    int h, w ;
    cin>> h >> w ;

    vector<string> a(h) ;
    for(int i = 0 ; i < h ; i++){
        cin>> a[i] ;
    }

    int mod = 1e9 + 7 ;

    vector<vector<int>> dp(h, vector<int>(w)) ;

    vector<vector<int>> row(h, vector<int>(w, 0)) ; 
    vector<vector<int>> col(h, vector<int>(w, 0)) ; 
    vector<vector<int>> diag(h, vector<int>(w, 0)) ;

    if(a[0][0] == '#' || a[h - 1][w - 1] == '#'){
        cout<< 0 <<endl ;
        return ;
    }

    dp[h - 1][w - 1] = 1 ;
    row[h - 1][w - 1] = 1 ;
    col[h - 1][w - 1] = 1 ;
    diag[h - 1][w - 1] = 1 ;

    for(int i = h - 1 ; i >= 0 ; i--){
        for(int j = w - 1 ; j >= 0 ; j--){
            if(i == h - 1 && j == w - 1) continue ;
            if(a[i][j] == '#'){
                dp[i][j] = 0 ;
                row[i][j] = 0 ;
                col[i][j] = 0 ;
                diag[i][j] = 0 ;
                continue ;
            } 
                
            int sum = 0 ;
            if(j + 1 < w) sum = (sum + row[i][j + 1]) % mod ;
            if(i + 1 < h) sum = (sum + col[i + 1][j]) % mod ;
            if(i + 1 < h && j + 1 < w) sum = (sum + diag[i + 1][j + 1]) % mod ;
            dp[i][j] = sum ;
            // dp[i][j] = row[i][j + 1] + col[i + 1][j] + diag[i + 1][j + 1] ;

            row[i][j] = dp[i][j] ;
            col[i][j] = dp[i][j] ;
            diag[i][j] = dp[i][j] ;

            if(j + 1 < w) row[i][j] = (row[i][j] + row[i][j + 1]) % mod ;
            if(i + 1 < h) col[i][j] = (col[i][j] + col[i + 1][j]) % mod ;
            if(i + 1 < h && j + 1 < w) diag[i][j] = (diag[i][j] + diag[i + 1][j + 1]) % mod ;
            
        }
    }

    cout<< dp[0][0] <<endl ;
    
    
}





int main() {
#ifndef ONLINE_JUDGE
    freopen("Error.txt", "w", stderr);
#endif
    fastio();

    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }
}


