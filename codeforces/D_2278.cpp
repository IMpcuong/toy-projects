#include <bits/stdc++.h>

// clang++ -isystem . -std=c++20 -g -Wall -Wextra -fsanitize=address -O3 tmpl.cpp -o out

using namespace std;

template <typename A, typename B>
ostream &operator<<(ostream &os, const pair<A, B> &p) { return os << '(' << p.first << ", " << p.second << ')'; }

template <typename ...Args>
ostream &operator<<(ostream &os, const tuple<Args...> &t)
{
  os << '{';
  string sep;
  apply([&](auto &&...args) { ((os << sep << args, sep = ", "), ...); }, t);
  return os << '}';
}

template <typename T_container,
          typename T = typename enable_if<!is_same<T_container, string>::value,
                                                   typename T_container::value_type>::type>
ostream &operator<<(ostream &os, const T_container &v)
{
  os << '{';
  string sep;
  for (const T &x : v)
    os << sep << x, sep = ", ";
  return os << '}';
}

template <typename... Args>
void print(const Args &...args)
{
  bool end = true;
  ((cout << (end ? (end = false, "") : " ") << args), ...);
}

template <typename... Args>
void println(const Args &...args)
{
  bool end = true;
  ((cout << (end ? (end = false, "") : " ") << args), ...) << "\n";
}

void dbg_out() { cerr << endl; }

template <typename Head, typename... Tail>
void dbg_out(Head H, Tail... T)
{
  cerr << ' ' << H;
  dbg_out(T...);
}

// #define LOCAL 1

#ifdef LOCAL
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)
#else
#define dbg(...)
#endif

#define ar array
#define sza(x) ((int)x.size())
#define all(a) (a).begin(), (a).end()
#define prec(k) cout << fixed << setprecision(k);
#define ceildiv(n, k) (((n) + (k) - 1) / (k))

using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using point = complex<double>;

const int MAX_N = 1e5 + 5;
const ll MOD = 1e9 + 7;
const ll INF = 1e9;
const ld EPS = 1e-9;

inline ll gcd(ll a, ll b) { return b == 0 ? a : gcd(b, a % b); }
inline ll lcm(ll a, ll b) { return a / gcd(a, b) * b; }

template <typename T>
concept Input_Streamable_Type = requires(T stdin_data)
{
  cin >> stdin_data;
};

template <Input_Streamable_Type IST>
inline IST nxt()
{
  IST x;
  cin >> x;
  return x;
}

void solve()
{
  auto n = nxt<int>();
  vector<int64_t> a(n);
  ranges::generate(a, nxt<int64_t>);
  if (n == ranges::count(a, a.front()))
  {
    println(0, 0);
    return;
  }

  map<int64_t, int> freq = {};
  for (const auto &num : a)
    freq[num]++;

  const int distinct_quan = sza(freq);
  vector<int> pref_freq_sums = {0};
  pref_freq_sums.reserve(distinct_quan + 1);
  for (const auto &[_, f] : freq)
    pref_freq_sums.emplace_back(pref_freq_sums.back() + f);

  int mid_layer = 0;
  while (2 * pref_freq_sums[mid_layer + 1] <= n)
    mid_layer++;

  vector<int64_t> a_set;
  a_set.reserve(distinct_quan);
  for (const auto &[num, _] : freq)
    a_set.emplace_back(num);
  auto calc_optim_cost_and_op = [&]() -> pll
  {
#if 0
    auto it = freq.cbegin();
    ranges::advance(it, mid_layer);
    int64_t mid_num = it->first;
#endif

    pll ans = {};
    for (int i = mid_layer - 1; i >= 0; i--)
    {
      int64_t gap = a_set[i + 1] - a_set[i];
      ans.first += 1LL * pref_freq_sums[i + 1] * gap;
      ans.second += gap;
    }

    for (int i = mid_layer + 1; i < distinct_quan; i++)
    {
      int64_t gap = a_set[i] - a_set[i - 1];
      ans.first += 1LL * (n - pref_freq_sums[i]) * gap;
      ans.second += gap;
    }

    return ans;
  };

  pll cost_and_op = calc_optim_cost_and_op();
  println(cost_and_op.first, cost_and_op.second);
}

int main()
{
  ios_base::sync_with_stdio(0);
  cin.exceptions(ios::badbit | ios::failbit);
  cin.tie(0);
  cout.tie(0);

  int tc = 1;
  cin >> tc;
  for (int t = 1; t <= tc; t++)
  {
    // cout << "Case #" << t << ": "; // @Warn: Commenting before submission.
    solve();
  }
}
