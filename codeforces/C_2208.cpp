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
#define prec(value, k) cout << fixed << setprecision(k) << (value) << "\n";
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
  auto task_quan = nxt<int>();
  vector<int> task_scores(task_quan);
  vector<int> task_difficulty_percents(task_quan);
  for (int task_idx = 0; task_idx < task_quan; task_idx++)
  {
    task_scores[task_idx] = nxt<int>();
    task_difficulty_percents[task_idx] = nxt<int>();
  }

  //
  // @Note:
  //   Backward DP:
  //     max_score_from_task_onward := max points earnable from tasks [task_idx, task_quan)
  //                                   when starting them with stamina = 1.
  //   Points scale linearly with stamina, so with stamina S the same suffix yields S * that value.
  //
  ld max_score_from_task_onward = 0.0L; // no tasks left -> no points
  for (int task_idx = task_quan - 1; task_idx >= 0; task_idx--)
  {
    ld stamina_kept_ratio = (100 - task_difficulty_percents[task_idx]) / 100.0L;
    ld score_if_skip_task = max_score_from_task_onward;
    ld score_if_complete_task = task_scores[task_idx]
        + stamina_kept_ratio * max_score_from_task_onward;
    max_score_from_task_onward = max(score_if_skip_task, score_if_complete_task);
  }

  prec(max_score_from_task_onward, 10);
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
