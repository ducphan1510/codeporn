#include <bits/stdc++.h>
using namespace std;
const int MAXN = 100005;
int tree[4 * MAXN];
int lazy_tag[4 * MAXN];
int P[MAXN];

void push_down(int node) {
    if (lazy_tag[node] != 0) {
        int left = 2 * node;
        int right = 2 * node + 1;

        tree[left] += lazy_tag[node];
        lazy_tag[left] += lazy_tag[node];

        tree[right] += lazy_tag[node];
        lazy_tag[right] += lazy_tag[node];

        lazy_tag[node] = 0;
    }
}

void build(int node, int L, int R) {
    if (L == R) {
        tree[node] = P[L];
        return;
    }
    int mid = (L + R) / 2;
    build(2 * node, L, mid);
    build(2 * node + 1, mid + 1, R);
    tree[node] = min(tree[2 * node], tree[2 * node + 1]);
}

void update(int node, int L, int R, int ql, int qr, int val) {
    if (ql > R || qr < L) return;
    if (ql <= L && R <= qr) {
        tree[node] += val;
        lazy_tag[node] += val;
        return;
    }
    push_down(node);
    int mid = (L + R) / 2;
    update(2 * node, L, mid, ql, qr, val);
    update(2 * node + 1, mid + 1, R, ql, qr, val);
    tree[node] = min(tree[2 * node], tree[2 * node + 1]);
}

int query_min(int node, int L, int R, int ql, int qr) {
    if (ql > R || qr < L) return 1e9;
    if (ql <= L && R <= qr) return tree[node];

    push_down(node);
    int mid = (L + R) / 2;
    int res1 = query_min(2 * node, L, mid, ql, qr);
    int res2 = query_min(2 * node + 1, mid + 1, R, ql, qr);
    return min(res1, res2);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, M;
    cin >> N >> M;

    string S;
    cin >> S;

    S = " " + S;

    for (int i = 1; i <= N; ++i) {
        P[i] = P[i - 1] + (S[i] == '(' ? 1 : -1);
    }

    build(1, 1, N);

    for (int i = 0; i < M; ++i) {
        int type;
        cin >> type;

        if (type == 0) {
            int pos;
            char ch;
            cin >> pos >> ch;

            if (S[pos] != ch) {
                int delta = (ch == '(' ? 2 : -2);
                update(1, 1, N, pos, N, delta);
                S[pos] = ch;
            }
        } else if (type == 1) {
            int L, R;
            cin >> L >> R;

            if ((R - L + 1) % 2 != 0) {
                cout << 0;
                continue;
            }

            int val_R = query_min(1, 1, N, R, R);
            int val_L_minus_1 = (L == 1) ? 0 : query_min(1, 1, N, L - 1, L - 1);

            if (val_R != val_L_minus_1) {
                cout << 0;
            } else {
                int min_in_range = query_min(1, 1, N, L, R);
                if (min_in_range >= val_L_minus_1) {
                    cout << 1;
                } else {
                    cout << 0;
                }
            }
        }
    }

    return 0;
}
