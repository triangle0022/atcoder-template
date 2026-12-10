//https://github.com/triangle0022/atcoder-template
#include <bits/stdc++.h>
#include <atcoder/all>
typedef long long ll;
typedef unsigned int uint;
typedef unsigned long long ull;
using namespace std;
using namespace atcoder;
typedef pair<ll,ll> pll;
using mint = modint998244353;
ll p = 998244353;
ll INF = 2000000000000000010;
vector<ll> di = {0,-1,0,1};
vector<ll> dj = {1,0,-1,0};
vector<ll> di8 = {0,-1,-1,-1,0,1,1,1};
vector<ll> dj8 = {1,1,0,-1,-1,-1,0,1};

#pragma region TEMPLATE

#define all(a) (a).begin(), (a).end()

bool in(ll i,ll mx){
  return (0 <= i && i < mx);
}
bool in(ll i,ll j,ll H,ll W){
  return in(i,H)&&in(j,W);
}

ll ceil(ll a,ll b){
  assert(b > 0);
  return a/b + (a%b > 0);
}

ll floor(ll a,ll b){
  assert(b > 0);
  return a/b - (a%b < 0);
}

ostream& operator<<(ostream& os, const mint& a){
    return os << a.val();
}

istream& operator>>(istream& is, mint& a){
    ll x;
    is >> x;
    a = x;
    return is;
}

template<class T> bool chmax(T &a, const T &b) { if (a < b) { a = b; return 1; } return 0; }
template<class T> bool chmin(T &a, const T &b) { if (b < a) { a = b; return 1; } return 0; }

template<class T>
void sort_unique(vector<T>& a){
    sort(a.begin(), a.end());
    a.erase(unique(a.begin(), a.end()), a.end());
}

template<class T>
vector<ll> compress(const vector<T>& a){
    vector<T> b = a;
    sort_unique(b);

    vector<ll> ret;
    ret.reserve(a.size());

    for(auto& x : a){
        ret.push_back(
            lower_bound(b.begin(), b.end(), x) - b.begin()
        );
    }
    return ret;
}

template<class T>
void print(const vector<T>& a){
    for(ll i = 0; i < (ll)a.size(); i++){
        if(i) cout << " ";
        cout << a[i];
    }
    cout << "\n";
}

template<class T>
istream& operator>>(istream& is, vector<T>& a){
    for(auto& x : a) is >> x;
    return is;
}

template<class T>
void sort(T& a){
    std::sort(a.begin(), a.end());
}
template<class T, class F>
void sort(T& a, F f){
    std::sort(a.begin(), a.end(), f);
}


void yn(bool a){
  if(a){
    cout << "Yes" <<endl;
  }
  else{
    cout << "No" << endl;
  }
}

ll mex(const vector<ll>& a){
  ll n = (ll)a.size();
  vector<int> b(n+1,0);
  for(ll i = 0;i<n;i++){
    if(a[i] < n && a[i] >= 0){
      b[a[i]]++;
    }
  }
  for(ll i = 0;i<n+1;i++){
    if(b[i] == 0){
      return i;
    }
  }
  return 0;
}

void init() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  std::cout << std::fixed << std::setprecision(10);
}


template<class T>
vector<vector<T>> vec_seki(
    const vector<vector<T>>& a,
    const vector<vector<T>>& b
){
    assert(!a.empty() && !b.empty());
    assert(a[0].size() == b.size());

    vector<vector<T>> ans(
        a.size(), vector<T>(b[0].size(), 0)
    );

    for(ll i = 0; i < (ll)a.size(); i++){
        for(ll k = 0; k < (ll)b.size(); k++){
            for(ll j = 0; j < (ll)b[0].size(); j++){
                ans[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    return ans;
}



template<class T>
vector<pair<T,ll>> runlength(const vector<T>& vec){
  vector<pair<T,ll>> ret;
  if(vec.size()==0){
    return ret;
  }
  pair<T,ll> temp;
  temp.first = vec[0];
  temp.second = 1;
  ret.push_back(temp);
  T mae = vec[0];
  for(ll i = 1;i<(ll)vec.size();i++){
    if(vec[i] != mae){
      temp.first = vec[i];
      temp.second = 1;
      ret.push_back(temp);
      mae = vec[i];
    }
    else{
      ret[ret.size()-1].second++;
    }
  }
  return ret;
}

ll bintoll(const string& S){
  ll ret = 0;
  ll n = (ll)S.size();
  for(ll i = 0;i<n;i++){
    if(S[i] == '1'){
      ret += 1LL<<(n-1-i);
    }
  }
  return ret;
}

string lltobin(const ll N){
    if(N==0) return "0";
    string S;
    ll Nco = N;
    while(Nco!= 0){
        S += char('0' + (Nco&1));
        Nco >>= 1;
    }
    reverse(S.begin(),S.end());
    return S;
}

#pragma endregion

#pragma region HEURISTIC

struct Timer {
    using Clock = chrono::steady_clock;
    Clock::time_point start = Clock::now();

    double elapsed() const {
        return chrono::duration<double>(Clock::now() - start).count();
    }
};

struct Random {
    mt19937 rng;
    explicit Random(uint32_t seed = 42) : rng(seed) {}

    // [0, n)
    int operator()(int n) {
        assert(n > 0);
        return uniform_int_distribution<int>(0, n - 1)(rng);
    }

    // [l, r]
    int operator()(int l, int r) {
        assert(l <= r);
        return uniform_int_distribution<int>(l, r)(rng);
    }

    // [0, 1)
    double real() {
        return generate_canonical<double, 53>(rng);
    }
};

// Score maximization; T = 0 means hill climbing.
bool accept(double diff, double temp, Random& rnd) {
    return diff >= 0 || (temp > 0 && rnd.real() < exp(diff / temp));
}

// Geometric cooling, progress in [0, 1].
double temperature(double T0, double T1, double progress) {
    assert(T0 > 0 && T1 > 0);
    progress = clamp(progress, 0.0, 1.0);
    return T0 * pow(T1 / T0, progress);
}

#pragma endregion


/*
========== HEURISTIC TEMPLATE ==========

Timer timer;
  timer.elapsed() : 経過時間（秒）

Random rnd;
  rnd(n)     : [0,n) の整数乱数
  rnd(l,r)   : [l,r] の整数乱数
  rnd.real() : [0,1) の実数乱数
  Random rnd(seed) : シード指定（default:42）

accept(diff,temp,rnd)
  diff = 変更後スコア - 変更前スコア
  スコア最大化を想定
  temp = 0 : 山登り
  temp > 0 : 焼きなまし

temperature(T0,T1,progress)
  T0 : 初期温度
  T1 : 終了温度
  progress : 経過時間の割合 [0,1]
  指数冷却によって温度を計算

========== 注意事項 ==========

・時間制限には余裕を持たせる
・差分計算はassertで検証する
・棄却時は状態を完全に復元する
・現在解と最良解を別々に管理する
・最後に出力するのは最良解
・温度はスコアの変化量に合わせる
・温度更新は256試行に1回程度でもよい
  （1試行が重い場合は更新間隔を短くする）

========================================
*/

int main() {
  Timer timer;
  init();
  Random rnd;

  ll N;
  cin >> N;

  // ここにプログラムを追記
}
