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

void bfs(const int &prod_w, const int &from_vert,
    const int &vert_quan, const vector<vector<int>> &routes,
    vector<vector<int>> &prod_worst_routes)
{
  if (from_vert == 0)
    return;

  queue<int> order;
  order.push(from_vert);

  vector<int> dists(vert_quan, 0);
  while (!order.empty())
  {
    int cur_vert = order.front();
    order.pop();
    for (const auto &to_vert : routes[cur_vert])
    {
      if (dists[to_vert] == 0)
      {
        dists[to_vert] = dists[cur_vert] + 1;
        if (to_vert == 0)
          break;
        order.push(to_vert);
      }
    }
  }

  int min_route_len = dists[0];
  prod_worst_routes[prod_w].emplace_back(min_route_len);
}

void solve()
{
  auto vert_quan = nxt<int>();
  auto route_quan = nxt<int>();
  auto prod_quan = nxt<int>();
  vector<int> prod_by_verts(vert_quan);
  ranges::generate_n(prod_by_verts.begin(), vert_quan, nxt<int>);
  ranges::for_each(prod_by_verts, [](auto &weight) { return weight--; });

  vector<vector<int>> routes(route_quan);
  for (const auto _ : views::iota(0, route_quan))
  {
    auto from = nxt<int>() - 1;
    auto to   = nxt<int>() - 1;
    routes[from].emplace_back(to);
    routes[to].emplace_back(from);
  }
  map<int, vector<int>> prod_locs;
  for (int vert_id = 0; vert_id < vert_quan; vert_id++)
    prod_locs[prod_by_verts[vert_id]].emplace_back(vert_id);
  // ranges::for_each(prod_locs, [](const auto &p) { println(p.first, p.second); });

  vector<vector<int>> prod_worst_routes(prod_quan);
  prod_worst_routes[prod_by_verts[0]] = {0};
  for (const auto &[prod_w, verts] : prod_locs)
  {
    for (const auto &from_vert : verts)
      bfs(prod_w, from_vert, vert_quan, routes, prod_worst_routes);
  }

  // println(prod_worst_routes);
  for (auto it = prod_worst_routes.cbegin(); it != prod_worst_routes.cend(); it++)
  {
    int worst = *ranges::max_element(*it);
    if (it != prod_worst_routes.cend() - 1)
    {
      print(worst, "");
      continue;
    }
    println(worst);
  }
}

int main()
{
  ios_base::sync_with_stdio(0);
  cin.exceptions(ios::badbit | ios::failbit);
  cin.tie(0);
  cout.tie(0);

  int tc = 1;
  // cin >> tc;
  for (int t = 1; t <= tc; t++)
  {
    // cout << "Case #" << t << ": "; // @Warn: Commenting before submission.
    solve();
  }
}
