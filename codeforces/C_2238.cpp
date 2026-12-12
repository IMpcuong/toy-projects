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

const int MAX_N = 2e5 + 5;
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

struct _freq
{
  int v = 0;
};
static map<int, _freq> height_freq = {};
static map<pair<int, int>, int> owned_by = {};

void dfs_to_calc_guild_quan(const int &from_node,
    const vector<vector<int>> &adjacents,
    vector<int> &heights,
    vector<int> &guild_quans)
{
  guild_quans[from_node]++;
  if (adjacents[from_node].empty())
    return;

  int cur_height = heights[from_node];
  int adj_cnt = sza(adjacents[from_node]);
  if (adj_cnt == 1)
  {
    int adj_node = adjacents[from_node].front();
    heights[adj_node] = cur_height + 1;
    height_freq[cur_height + 1].v++;
    dfs_to_calc_guild_quan(adj_node, adjacents, heights, guild_quans);
  }
  else
  {
    guild_quans[from_node]++;
    auto cur_height_freq = height_freq;
    for (const int &adj_node : adjacents[from_node])
    {
      heights[adj_node] = cur_height + 1;
      height_freq[cur_height + 1].v++;
      dfs_to_calc_guild_quan(adj_node, adjacents, heights, guild_quans);
    }
    int cur_f = height_freq[cur_height + 1].v - cur_height_freq[cur_height + 1].v;
    owned_by[{cur_height + 1, cur_f}] = from_node;

    for (const auto &[h, f] : height_freq)
    {
      // println(h, f.v, cur_height_freq[h].v, owned_by[{h, f.v}]);
      if (h - cur_height == 1 || owned_by[{h, f.v}] != from_node)
        continue;
      if (f.v > cur_height_freq[h].v && f.v > 1)
        guild_quans[from_node]++;
    }
  }
}

void solve()
{
  auto node_quan = nxt<int>();
  vector<int> parents(node_quan);
  for (int node = 1; node < node_quan; node++)
    parents[node] = nxt<int>() - 1;

  vector<vector<int>> adjacents(node_quan);
  for (int node = 1; node < node_quan; node++)
    adjacents[parents[node]].emplace_back(node);

  constexpr int root = 0;
  vector<int> guild_quans(node_quan, 0);
  vector<int> heights(node_quan, 0);
  dfs_to_calc_guild_quan(root, adjacents, heights, guild_quans);
  // println(">>> h:", heights);
  println(">>> g:", guild_quans);
  println(accumulate(all(guild_quans), 0));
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
    cout << "Case #" << t << ":\n"; // @Warn: Commenting before submission.
    solve();
  }
}
