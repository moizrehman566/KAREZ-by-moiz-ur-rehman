// KAREZ-26 | Moiz ur Rehman | 601179
#include <iostream>
#include <iomanip>
using namespace std;
const int MOD = 1000000007;
const char types[] = "?HSRF";
// Add one value to a running signature.
void add(long long &s, long long x) {
    s = (31 * s + x) % MOD;
}

// Advance the seed and return its new value.
long long nextRandom(long long &state) {
    state = state * 48271 % 2147483647;
    return state;
}

// Draw one number between the two limits, inclusive.
int rnd(long long &state, int lo, int hi) {
    return lo + nextRandom(state) % (hi - lo + 1);
}

// Reset the seed for this ID and part, then discard ten draws.
void startPart(long long &state, int id, int part) {
    state = id * 10 + part;
    for (int i = 0; i < 10; i++)
        nextRandom(state);
}

// Count characters before the end marker.
int length(const char a[]) {
    int n = 0;
    while (a[n])
        n++;
    return n;
}

// Copy a text including its end marker into the destination.
void copyText(char dest[], const char src[]) {
    int i = 0;
    while (src[i]) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = 0;
}

// Return zero for equal words or the difference at their first mismatch.
int compare(const char a[], const char b[]) {
    int i = 0;
    while (a[i] && a[i] == b[i])
        i++;
    return a[i] - b[i];
}

// Change lowercase letters in a word to capitals.
void capital(char a[]) {
    for (int i = 0; a[i]; i++)
        if (a[i] >= 'a' && a[i] <= 'z')
            a[i] -= 32;
}

// Separate a line into capitalized words and return their count.
int split(char line[], char word[][101]) {
    int i = 0, n = 0;
    while (line[i]) {
        while (line[i] && line[i] <= ' ')
            i++;
        if (!line[i])
            break;
        int j = 0;
        while (line[i] > ' ')
            word[n][j++] = line[i++];
        word[n][j] = 0;
        capital(word[n]);
        n++;
    }
    return n;
}

// Convert a word to an integer or return -1 for invalid input.
int number(char a[]) {
    if (!a[0] || length(a) > 9)
        return -1;
    int x = 0;
    for (int i = 0; a[i]; i++) {
        if (a[i] < '0' || a[i] > '9')
            return -1;
        x = x * 10 + a[i] - '0';
    }
    return x;
}

// Compute parameters in table order and optionally show them.
void parameters(int id, int p[], long long &s, bool show) {
    const char name[][6] = {"N",  "PCT", "VAR", "M",  "Q",  "R", "C",
                            "SM", "DIR", "KW",  "KB", "NR", "K"};
    p[0] = 12 + id % 7;
    p[1] = 40 + id % 31;
    p[2] = id % 2;
    p[3] = 10 + id % 6;
    p[4] = 12000 + 500 * (id % 13);
    p[5] = 12 + id % 5;
    p[6] = 16 + id / 10 % 7;
    p[7] = 5 + id / 100 % 3;
    p[8] = id % 8;
    p[9] = 2 + id / 1000 % 3;
    p[10] = 3 + id / 10000 % 4;
    p[11] = 6 + id / 7 % 3;
    p[12] = 20 + id % 11;
    for (int i = 0; i < 13; i++) {
        add(s, p[i]);
        if (show)
            cout << name[i] << " = " << p[i] << '\n';
    }
}

// Draw a code for row i until it differs from all earlier codes.
void makeCode(long long &state, char code[][7], int i) {
    bool repeat;
    do {
        code[i][0] = 'A' + rnd(state, 0, 25);
        code[i][1] = 'A' + rnd(state, 0, 25);
        code[i][2] = '-';
        int x = rnd(state, 100, 999);
        for (int j = 5; j >= 3; j--) {
            code[i][j] = '0' + x % 10;
            x /= 10;
        }
        code[i][6] = 0;
        repeat = false;
        for (int j = 0; j < i; j++)
            if (compare(code[i], code[j]) == 0)
                repeat = true;
    } while (repeat);
}

// Fill parallel arrays from the seed and return total demand.
long long people(int id, int n, char code[][7], int t[], int row[], int col[],
                 long long d[], long long &s, bool show) {
    long long state, total = 0, sum[5] = {};
    int count[5] = {};
    int low[] = {0, 50, 200, 300, 5}, high[] = {0, 400, 1500, 6000, 60},
        rate[] = {0, 120, 20, 75, 3000};
    startPart(state, id, 1);
    if (show)
        cout << "No   Code Type  Size  Demand   LR  LC\n";
    for (int i = 0; i < n; i++) {
        int x = rnd(state, 1, 100);
        int k = x <= 8 ? 1 : x <= 20 ? 2 : x <= 40 ? 4 : 3;
        t[i] = k;
        int size = rnd(state, low[k], high[k]);
        makeCode(state, code, i);
        row[i] = rnd(state, 0, 99);
        col[i] = rnd(state, 0, 99);
        d[i] = size * rate[k];
        count[k]++;
        sum[k] += d[i];
        total += d[i];
        add(s, k);
        add(s, size);
        for (int j = 0; j < 6; j++)
            add(s, code[i][j]);
        add(s, row[i]);
        add(s, col[i]);
        add(s, d[i]);
        if (show)
            cout << setw(2) << i + 1 << " " << code[i] << setw(4) << types[k] << setw(6)
                 << size << setw(8) << d[i] << setw(5) << row[i] << setw(4) << col[i]
                 << '\n';
    }
    add(s, total);
    if (show) {
        for (int k = 1; k <= 4; k++)
            cout << types[k] << " count " << count[k] << " demand " << sum[k] << '\n';
        cout << "D = " << total << '\n';
    }
    return total;
}

// Sort row numbers by code, then search the sorted list for the target.
void findCode(int n, char code[][7], char target[]) {
    int order[18];
    for (int i = 0; i < n; i++) {
        int j = i;
        while (j > 0 && compare(code[order[j - 1]], code[i]) > 0) {
            order[j] = order[j - 1];
            j--;
        }
        order[j] = i;
    }
    int lo = 0, hi = n - 1, calls = 0;
    while (lo <= hi) {
        int mid = (lo + hi) / 2, i = order[mid];
        int diff = compare(code[i], target);
        calls++;
        if (diff == 0) {
            cout << "Mohalla " << i + 1 << " " << target << " comparisons " << calls
                 << '\n';
            return;
        }
        if (diff < 0)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    cout << "NOT FOUND comparisons " << calls << '\n';
}

// Insert each index in priority order. Equal demands keep their input order.
void priorityOrder(int n, int t[], long long d[], int var, int order[]) {
    for (int i = 0; i < n; i++) {
        int j = i;
        while (j > 0) {
            int prev = order[j - 1];
            bool earlier = var ? d[i] > d[prev] : d[i] < d[prev];
            if (t[i] > t[prev] || (t[i] == t[prev] && !earlier))
                break;
            order[j] = prev;
            j--;
        }
        order[j] = i;
    }
}

// Policy B: divide water among the listed rows and award leftover litres.
void proportional(int n, int list[], long long d[], long long water, long long a[]) {
    long long total = 0, rem[18], left = water;
    for (int j = 0; j < n; j++)
        total += d[list[j]];
    for (int j = 0; j < n; j++) {
        int i = list[j];
        a[i] = water * d[i] / total;
        rem[j] = water * d[i] % total;
        left -= a[i];
    }
    while (left > 0) {
        int best = 0;
        for (int j = 1; j < n; j++)
            if (rem[j] > rem[best])
                best = j;
        a[list[best]]++;
        rem[best] = -1;
        left--;
    }
}

// Policy C: share a common litre limit, repeatedly removing satisfied rows.
void equalShare(int n, long long d[], long long water, long long a[]) {
    while (water > 0) {
        int active = 0;
        for (int i = 0; i < n; i++)
            if (a[i] < d[i])
                active++;
        long long amount = water / active;
        if (amount == 0)
            amount = 1;
        for (int i = 0; i < n && water > 0; i++) {
            long long give = d[i] - a[i];
            if (give > amount)
                give = amount;
            a[i] += give;
            water -= give;
        }
    }
}

// Calculate the four scores and include A and B in the signature.
void scores(int n, long long d[], long long a[], char policy, long long &s, bool show) {
    int full = 0, zero = 0, least = 100, sum = 0;
    for (int i = 0; i < n; i++) {
        int pct = a[i] * 100 / d[i];
        if (pct < least)
            least = pct;
        sum += pct;
        if (a[i] == d[i])
            full++;
        if (!a[i])
            zero++;
    }
    if (policy != 'C') {
        add(s, full);
        add(s, zero);
        add(s, least);
        add(s, sum / n);
    }
    if (show)
        cout << policy << " FULL " << full << " ZERO " << zero << " MIN% " << least
             << " AVG% " << sum / n << '\n';
}

// Search a sorted copy for three limits and record both comparison counts.
void searches(int n, long long d[], long long v, long long &s, bool show) {
    long long sorted[18], limits[] = {v / n, 50000, 250000};
    for (int i = 0; i < n; i++) {
        int j = i;
        while (j > 0 && sorted[j - 1] > d[i]) {
            sorted[j] = sorted[j - 1];
            j--;
        }
        sorted[j] = d[i];
    }
    for (int k = 0; k < 3; k++) {
        long long x = limits[k];
        int lo = 0, hi = n, pos = 0, b = 0, l = 0;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            b++;
            if (sorted[mid] <= x)
                lo = mid + 1;
            else
                hi = mid;
        }
        while (pos < n) {
            l++;
            if (sorted[pos] > x)
                break;
            pos++;
        }
        add(s, x);
        add(s, lo);
        add(s, b);
        add(s, l);
        if (show)
            cout << "X " << x << " binary " << lo << " (" << b << " comparisons) linear "
                 << pos << " (" << l << " comparisons)\n";
    }
}

// Apply all policies to the same demand array and return P2 through s.
void share(int n, int t[], long long d[], long long v, int var, long long &s, bool show) {
    int order[18], list[18];
    long long a[18], b[18], c[18] = {}, left = v;
    priorityOrder(n, t, d, var, order);
    add(s, v);
    if (show)
        cout << "V = " << v << "\nOrder:";
    for (int j = 0; j < n; j++) {
        int i = order[j];
        list[j] = j;
        a[i] = left < d[i] ? left : d[i];
        left -= a[i];
        if (show)
            cout << " " << i + 1;
    }
    proportional(n, list, d, v, b);
    equalShare(n, d, v, c);
    if (show)
        cout << "\nNo    Demand         A         B         C\n";
    for (int i = 0; i < n; i++) {
        add(s, a[i]);
        if (show)
            cout << setw(2) << i + 1 << setw(10) << d[i] << setw(10) << a[i] << setw(10)
                 << b[i] << setw(10) << c[i] << '\n';
    }
    for (int i = 0; i < n; i++)
        add(s, b[i]);
    scores(n, d, a, 'A', s, show);
    scores(n, d, b, 'B', s, show);
    scores(n, d, c, 'C', s, show);
    searches(n, d, v, s, show);
}

// Try TAKE before SKIP. Version controls which branches to avoid.
// Return the best selection, its totals and the number of calls by reference.
void choose(int i, int n, int q, int size[], int priority[], int version, int litres,
            int points, bool used[], bool best[], int &bestL, int &bestP, int &calls) {
    calls++;
    if (version == 3) {
        int possible = points;
        for (int j = i; j < n; j++)
            possible += priority[j];
        if (possible < bestP)
            return;
    }
    if (i == n) {
        if (litres <= q && (points > bestP || (points == bestP && litres < bestL))) {
            bestL = litres;
            bestP = points;
            for (int j = 0; j < n; j++)
                best[j] = used[j];
        }
        return;
    }
    if (version == 1 || litres + size[i] <= q) {
        used[i] = true;
        choose(i + 1, n, q, size, priority, version, litres + size[i], points + priority[i],
               used, best, bestL, bestP, calls);
    }
    used[i] = false;
    choose(i + 1, n, q, size, priority, version, litres, points, used, best, bestL, bestP,
           calls);
}

// Add selected request numbers and totals to P3 and optionally print them.
void groupResult(int n, bool best[], int litres, int points, long long &s, bool show) {
    if (show)
        cout << "Group:";
    for (int j = 0; j < n; j++)
        if (best[j]) {
            add(s, j + 1);
            if (show)
                cout << " " << j + 1;
        }
    add(s, points);
    add(s, litres);
    if (show)
        cout << " litres " << litres << " priority " << points << '\n';
}

// Generate requests, compare three searches and repeat on the first four.
void tanker(int id, int m, int q, long long &s, bool show) {
    int size[15], priority[15], q4 = 0;
    long long state;
    startPart(state, id, 3);
    if (show)
        cout << "Q = " << q << "\nNo  Litres  Priority\n";
    for (int i = 0; i < m; i++) {
        size[i] = rnd(state, 10, 90) * 100;
        priority[i] = rnd(state, 1, 9);
        if (i < 4)
            q4 += size[i];
        add(s, size[i]);
        add(s, priority[i]);
        if (show)
            cout << setw(2) << i + 1 << setw(8) << size[i] << setw(10) << priority[i]
                 << '\n';
    }
    q4 /= 2;
    bool same = true, used[15] = {}, best[4][15] = {};
    int l[4] = {}, p[4] = {}, calls[4] = {};
    for (int v = 0; v < 3; v++) {
        choose(0, m, q, size, priority, v + 1, 0, 0, used, best[v], l[v], p[v], calls[v]);
        for (int j = 0; j < m; j++)
            if (best[v][j] != best[0][j])
                same = false;
    }
    groupResult(m, best[0], l[0], p[0], s, show);
    for (int v = 0; v < 3; v++) {
        add(s, calls[v]);
        if (show)
            cout << "Version " << v + 1 << " calls " << calls[v] << '\n';
    }
    if (show)
        cout << "SAME ANSWER IN ALL VERSIONS: " << (same ? "YES" : "NO") << "\nQ4 = " << q4
             << '\n';
    choose(0, 4, q4, size, priority, 2, 0, 0, used, best[3], l[3], p[3], calls[3]);
    add(s, q4);
    groupResult(4, best[3], l[3], p[3], s, show);
    add(s, calls[3]);
    if (show)
        cout << "Small test calls " << calls[3] << '\n';
}

const int dr[] = {-1, 0, 1, 0}, dc[] = {0, 1, 0, -1};
const int directions[][4] = {{0, 1, 2, 3}, {1, 2, 3, 0}, {2, 3, 0, 1}, {3, 0, 1, 2},
                             {0, 3, 2, 1}, {3, 2, 1, 0}, {2, 1, 0, 3}, {1, 0, 3, 2}};
const char arrows[] = "^>v<";
const char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
// Return the size of a signed difference.
int absolute(int x) {
    return x < 0 ? -x : x;
}

// Check whether a coordinate is on the map.
bool inside(int i, int j, int r, int c) {
    return i >= 0 && i < r && j >= 0 && j < c;
}

// Average the old heights into a separate grid, then replace the input.
void smooth(int r, int c, int h[][22]) {
    int temp[16][22];
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) {
            int sum = h[i][j], count = 1;
            for (int k = 0; k < 4; k++) {
                int x = i + dr[k], y = j + dc[k];
                if (inside(x, y, r, c)) {
                    sum += h[x][y];
                    count++;
                }
            }
            temp[i][j] = sum / count;
        }
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            h[i][j] = temp[i][j];
}

// Build heights, special cells and rain from the ID and parameters.
void terrain(int id, int p[], int h[][22], char kind[][22], int rain[][22]) {
    long long state;
    startPart(state, id, 4);
    int r = p[5], c = p[6];
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            h[i][j] = rnd(state, 0, 499);
    for (int k = 0; k < p[7]; k++)
        smooth(r, c, h);
    int cr = rnd(state, 0, r - 1);
    int cc = rnd(state, 0, c - 1);
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            h[i][j] += 12 * (absolute(i - cr) + absolute(j - cc));
    for (int k = 0; k < p[9] + p[10]; k++) {
        int x, y;
        do {
            x = rnd(state, 0, r - 1);
            y = rnd(state, 0, c - 1);
        } while (kind[x][y]);
        kind[x][y] = k < p[9] ? 'W' : '#';
    }
    int sr = rnd(state, 0, r - 1);
    int sc = rnd(state, 0, c - 1);
    int peak = rnd(state, 60, 120);
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) {
            int mm = peak - 6 * (absolute(i - sr) + absolute(j - sc));
            rain[i][j] = mm < 0 || kind[i][j] == '#' ? 0 : mm;
        }
}

// Return the first steepest downhill direction, or -1 for a stop.
int downhill(int i, int j, int r, int c, int dir, int h[][22], char kind[][22]) {
    if (kind[i][j])
        return -1;
    int low = h[i][j], result = -1;
    for (int k = 0; k < 4; k++) {
        int d = directions[dir][k], x = i + dr[d], y = j + dc[d];
        if (inside(x, y, r, c) && kind[x][y] != '#' && h[x][y] < low) {
            low = h[x][y];
            result = d;
        }
    }
    return result;
}

// Follow arrows recursively, returning sink coordinates and saving each answer.
void findSink(int i, int j, int flow[][22], int sr[][22], int sc[][22], int &x, int &y,
              int &calls) {
    calls++;
    if (sr[i][j] != -1) {
        x = sr[i][j];
        y = sc[i][j];
        return;
    }
    int d = flow[i][j];
    if (d == -1) {
        x = i;
        y = j;
    } else
        findSink(i + dr[d], j + dc[d], flow, sr, sc, x, y, calls);
    sr[i][j] = x;
    sc[i][j] = y;
}

// Follow the same arrows without saved results and return the sink and count.
void findSinkPlain(int i, int j, int flow[][22], int &x, int &y, int &calls) {
    calls++;
    int d = flow[i][j];
    if (d == -1) {
        x = i;
        y = j;
        return;
    }
    findSinkPlain(i + dr[d], j + dc[d], flow, x, y, calls);
}

// Insert sinks in height order during a row-major scan. Return basin count.
int buildFlow(int r, int c, int dir, int h[][22], char kind[][22], int flow[][22],
              int row[], int col[]) {
    int n = 0;
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) {
            flow[i][j] = downhill(i, j, r, c, dir, h, kind);
            if (flow[i][j] != -1 || kind[i][j] == '#')
                continue;
            int k = n;
            while (k > 0 && h[row[k - 1]][col[k - 1]] > h[i][j]) {
                row[k] = row[k - 1];
                col[k] = col[k - 1];
                k--;
            }
            row[k] = i;
            col[k] = j;
            n++;
        }
    return n;
}

// Use both searches to label cells and accumulate basin sizes and water.
void labelMap(int r, int c, int flow[][22], char kind[][22], int rain[][22], int row[],
              int col[], char basin[][22], int cells[], int water[], int &fast, int &slow) {
    int sr[16][22], sc[16][22];
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) {
            sr[i][j] = -1;
            sc[i][j] = -1;
        }
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) {
            basin[i][j] = '#';
            if (kind[i][j] == '#')
                continue;
            int x, y, u, v;
            findSink(i, j, flow, sr, sc, x, y, fast);
            findSinkPlain(i, j, flow, u, v, slow);
            if (x != u || y != v)
                cout << "Sink mismatch\n";
            int k = 0;
            while (row[k] != x || col[k] != y)
                k++;
            basin[i][j] = letters[k];
            cells[k]++;
            water[k] += 200 * rain[i][j];
        }
}

// Display the arrows and basin names from the two grids.
void printMaps(int r, int c, int flow[][22], char kind[][22], char basin[][22]) {
    cout << "Flow\n";
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            int d = flow[i][j];
            char mark = d < 0 ? 'o' : arrows[d];
            if (kind[i][j])
                mark = kind[i][j];
            cout << mark;
        }
        cout << '\n';
    }
    cout << "Basins\n";
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++)
            cout << basin[i][j];
        cout << '\n';
    }
}

// Process either a test grid or the valley and return basin count and P4.
int solveMap(int r, int c, int dir, int h[][22], char kind[][22], int rain[][22],
             char basin[][22], int water[], long long &s, bool show, bool test) {
    int flow[16][22], row[352], col[352], cells[352] = {}, fast = 0, slow = 0;
    int n = buildFlow(r, c, dir, h, kind, flow, row, col);
    if (n > 52) {
        cout << "ERROR: more than 52 basins\n";
        return 0;
    }
    labelMap(r, c, flow, kind, rain, row, col, basin, cells, water, fast, slow);
    if (show && !test)
        cout << "Heights\n";
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            add(s, h[i][j]);
            if (show && !test)
                cout << setw(4) << h[i][j];
        }
        if (show && !test)
            cout << '\n';
    }
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            add(s, basin[i][j]);
    if (show) {
        printMaps(r, c, flow, kind, basin);
        cout << "Name Row Col Height Type      Cells   Litres\n";
    }
    for (int k = 0; k < n; k++) {
        int i = row[k], j = col[k];
        add(s, i);
        add(s, j);
        add(s, cells[k]);
        add(s, water[k]);
        if (show)
            cout << letters[k] << setw(7) << i << setw(4) << j << setw(7) << h[i][j]
                 << setw(9) << (kind[i][j] == 'W' ? "WELL" : "NATURAL") << setw(7)
                 << cells[k] << setw(9) << water[k] << '\n';
    }
    add(s, fast);
    add(s, slow);
    if (show)
        cout << "Calls with memory " << fast << " without memory " << slow << '\n';
    return n;
}

// Create symmetric pipes from a seed and connect each isolated prefix.
void network(int id, int n, int a[][8]) {
    long long state;
    startPart(state, id, 5);
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (rnd(state, 1, 100) <= 40)
                a[i][j] = a[j][i] = 1;
    for (int j = 1; j < n; j++) {
        bool connected = false;
        for (int i = 0; i < j; i++)
            if (a[i][j])
                connected = true;
        if (!connected)
            a[j - 1][j] = a[j][j - 1] = 1;
    }
}

// Copy the first n rows and columns into b.
void copyMatrix(int n, int a[][8], int b[][8]) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            b[i][j] = a[i][j];
}

// Multiply two matrices into out, reducing each product and sum.
void multiply(int n, int a[][8], int b[][8], int out[][8], int &calls) {
    calls++;
    int temp[8][8] = {};
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            for (int k = 0; k < n; k++) {
                long long term = (long long)a[i][k] * b[k][j] % 1000003;
                temp[i][j] = (temp[i][j] + term) % 1000003;
            }
    copyMatrix(n, temp, out);
}

// Return A to power k in out using half the exponent at each call.
void power(int n, int a[][8], int k, int out[][8], int &calls) {
    if (k == 1) {
        copyMatrix(n, a, out);
        return;
    }
    int half[8][8];
    power(n, a, k / 2, half, calls);
    multiply(n, half, half, out, calls);
    if (k % 2)
        multiply(n, out, a, out, calls);
}

// Print a square matrix using a given field width.
void printMatrix(int n, int a[][8], int width) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cout << setw(width) << a[i][j];
        cout << '\n';
    }
}

// Compare two walk counts and add the matrix and operation counts to P5.
void walks(int n, int a[][8], int k, long long &s, bool show) {
    int w[8][8], fast[8][8], slowCount = 0, fastCount = 0;
    copyMatrix(n, a, w);
    if (show) {
        cout << "A\n";
        printMatrix(n, a, 3);
    }
    for (int step = 2; step <= k; step++) {
        multiply(n, w, a, w, slowCount);
        if (show && step == 2) {
            cout << "A^2 diagonal:";
            for (int i = 0; i < n; i++)
                cout << " " << w[i][i];
            cout << "\nDegrees:";
            for (int i = 0; i < n; i++) {
                int degree = 0;
                for (int j = 0; j < n; j++)
                    degree += a[i][j];
                cout << " " << degree;
            }
            cout << "\nA^2 first row:";
            for (int j = 0; j < n; j++)
                cout << " " << w[0][j];
            cout << '\n';
        }
    }
    power(n, a, k, fast, fastCount);
    bool same = true;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            add(s, w[i][j]);
            if (w[i][j] != fast[i][j])
                same = false;
        }
    add(s, slowCount);
    add(s, fastCount);
    if (show) {
        cout << "W\n";
        printMatrix(n, w, 8);
        cout << "Multiplications repeated " << slowCount << " recursive " << fastCount
             << "\nSame matrix: " << (same ? "YES" : "NO") << '\n';
    }
}

// Expand row zero, even at zero entries. Return the determinant and count calls.
long long det(int m[][8], int size, int &calls) {
    calls++;
    if (size == 1)
        return m[0][0];
    long long answer = 0;
    for (int skip = 0; skip < size; skip++) {
        int small[8][8];
        for (int i = 1; i < size; i++) {
            int col = 0;
            for (int j = 0; j < size; j++)
                if (j != skip)
                    small[i - 1][col++] = m[i][j];
        }
        long long term = m[0][skip] * det(small, size - 1, calls);
        if (skip % 2)
            answer -= term;
        else
            answer += term;
    }
    return answer;
}

// Mark every vertex reachable from u using only the chosen pipes.
void visit(int u, int n, int chosen[][8], bool seen[]) {
    seen[u] = true;
    for (int v = 0; v < n; v++)
        if (chosen[u][v] && !seen[v])
            visit(v, n, chosen, seen);
}

// Try increasing pipe indices. Return checked groups and connected plans.
void groups(int start, int need, int n, int m, int u[], int v[], int chosen[][8],
            int &checked, int &plans) {
    if (need == 0) {
        checked++;
        bool seen[8] = {};
        visit(0, n, chosen, seen);
        for (int i = 0; i < n; i++)
            if (!seen[i])
                return;
        plans++;
        return;
    }
    for (int j = start; j <= m - need; j++) {
        int x = u[j], y = v[j];
        chosen[x][y] = chosen[y][x] = 1;
        groups(j + 1, need - 1, n, m, u, v, chosen, checked, plans);
        chosen[x][y] = chosen[y][x] = 0;
    }
}

// Build the pipe list and Laplacian, then count plans both ways.
void pipes(int n, int a[][8], int k, long long &s, bool show) {
    int u[28], v[28], m = 0, lap[8][8] = {}, chosen[8][8] = {};
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (a[i][j]) {
                u[m] = i;
                v[m] = j;
                m++;
                lap[i][i]++;
                lap[j][j]++;
                lap[i][j] = lap[j][i] = -1;
            }
    add(s, n);
    add(s, m);
    if (show)
        cout << m << " pipes:";
    for (int i = 0; i < m; i++) {
        add(s, u[i]);
        add(s, v[i]);
        if (show)
            cout << " " << letters[u[i]] << letters[v[i]];
    }
    if (show)
        cout << '\n';
    if (k > 0)
        walks(n, a, k, s, show);
    int calls = 0, checked = 0, plans = 0;
    long long count = n == 1 ? 1 : det(lap, n - 1, calls);
    groups(0, n - 1, n, m, u, v, chosen, checked, plans);
    add(s, count);
    add(s, calls);
    add(s, checked);
    add(s, plans);
    if (show)
        cout << "Plans by determinant " << count << " det calls " << calls
             << "\nPlans by groups " << plans << " groups checked " << checked << '\n';
}

// Write a six-digit ID and the shortened basin rows to text.
void encode(int id, int r, int c, char basin[][22], char text[]) {
    copyText(text, "KAREZ000000:");
    for (int i = 10; i >= 5; i--) {
        text[i] = '0' + id % 10;
        id /= 10;
    }
    int pos = 12;
    for (int i = 0; i < r; i++) {
        if (i)
            text[pos++] = '/';
        int j = 0;
        while (j < c) {
            char ch = basin[i][j];
            int count = 0;
            while (j < c && basin[i][j] == ch) {
                j++;
                count++;
            }
            if (count >= 10)
                text[pos++] = '0' + count / 10;
            if (count > 1)
                text[pos++] = '0' + count % 10;
            text[pos++] = ch;
        }
    }
    text[pos] = 0;
}

// Decode one run at a time and check every reconstructed cell.
bool roundTrip(char text[], int r, int c, char basin[][22]) {
    int pos = 12;
    char decoded[16][22];
    for (int i = 0; i < r; i++) {
        int j = 0;
        while (text[pos] && text[pos] != '/') {
            int count = 0;
            while (text[pos] >= '0' && text[pos] <= '9') {
                count = count * 10 + text[pos] - '0';
                pos++;
            }
            if (!count)
                count = 1;
            if (j + count > c || !text[pos])
                return false;
            for (int k = 0; k < count; k++)
                decoded[i][j++] = text[pos];
            pos++;
        }
        if (j != c)
            return false;
        if (i < r - 1 && text[pos++] != '/')
            return false;
    }
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            if (decoded[i][j] != basin[i][j])
                return false;
    return text[pos] == 0;
}

// Compute the report length, SMS count and hash for P6.
void sms(int id, int r, int c, char basin[][22], long long &s, bool show) {
    char text[400];
    encode(id, r, c, basin, text);
    int len = length(text), messages = (len + 159) / 160;
    long long hash = 0;
    for (int i = 0; i < len; i++)
        hash = (hash * 131 + text[i]) % MOD;
    add(s, len);
    add(s, messages);
    add(s, hash);
    bool ok = roundTrip(text, r, c, basin);
    if (show)
        cout << text << "\nLength " << len << " SMS " << messages << " hash " << hash
             << "\nROUND TRIP: " << (ok ? "OK" : "FAILED") << '\n';
}

// Match locations to basins and share each basin's water among its own rows.
void supply(int p[], char basin[][22], int count, int water[], int row[], int col[],
            char code[][7], long long d[], long long &s, bool show) {
    int n = p[0], cut = 0;
    char name[18];
    long long given[18] = {}, sent = 0, left = 0;
    for (int i = 0; i < n; i++) {
        name[i] = basin[row[i] * p[5] / 100][col[i] * p[6] / 100];
        if (name[i] == '#')
            cut++;
    }
    for (int k = 0; k < count; k++) {
        int list[18], size = 0;
        long long total = 0;
        for (int i = 0; i < n; i++)
            if (name[i] == letters[k]) {
                list[size++] = i;
                total += d[i];
            }
        long long available = water[k];
        if (available > total)
            available = total;
        proportional(size, list, d, available, given);
        left += water[k] - available;
    }
    if (show)
        cout << "No   Code Basin   Demand Received  Percent\n";
    for (int i = 0; i < n; i++) {
        add(s, name[i]);
        add(s, given[i]);
        sent += given[i];
        if (show) {
            cout << setw(2) << i + 1 << " " << code[i] << setw(6) << name[i] << setw(9)
                 << d[i] << setw(9) << given[i] << setw(8) << given[i] * 100 / d[i] << "%";
            if (name[i] == '#')
                cout << " CUT OFF";
            cout << '\n';
        }
    }
    add(s, sent);
    add(s, left);
    if (show)
        cout << "Delivered " << sent << " cut off " << cut << " water left " << left
             << '\n';
}

// Echo a line and return its word count, or -1 at end of input.
int readWords(char w[][101]) {
    char line[101];
    if (!cin.getline(line, 101))
        return -1;
    cout << ">> " << line << '\n';
    return split(line, w);
}

// Read a small height grid and show the resulting basins.
void testMap(int r, int c, int dir) {
    if (r < 1 || r > 16 || c < 1 || c > 22) {
        cout << "ERROR: bad number\n";
        return;
    }
    int h[16][22], rain[16][22] = {}, water[52] = {};
    char kind[16][22] = {}, basin[16][22], w[51][101];
    for (int i = 0; i < r; i++) {
        if (readWords(w) < c) {
            cout << "ERROR: missing value\n";
            return;
        }
        for (int j = 0; j < c; j++) {
            h[i][j] = number(w[j]);
            if (h[i][j] < 0) {
                cout << "ERROR: bad number\n";
                return;
            }
        }
    }
    long long s = 0;
    solveMap(r, c, dir, h, kind, rain, basin, water, s, true, true);
}

// Read m edges into a fresh matrix and show the two plan counts.
void testPipes(int n, int m) {
    if (n < 1 || n > 8 || m > 28) {
        cout << "ERROR: bad number\n";
        return;
    }
    int a[8][8] = {};
    char w[51][101];
    for (int i = 0; i < m; i++) {
        if (readWords(w) < 2) {
            cout << "ERROR: missing value\n";
            return;
        }
        int u = w[0][0] - 'A', v = w[1][0] - 'A';
        if (u < 0 || v < 0 || u >= n || v >= n || u == v) {
            cout << "ERROR: bad number\n";
            return;
        }
        a[u][v] = a[v][u] = 1;
    }
    long long s = 0;
    pipes(n, a, 0, s, true);
}

// Print one labelled signature.
void signature(int i, long long s) {
    cout << "P" << i << " SIGNATURE = " << s << '\n';
}

// Print all seven signatures and combine them in order.
void summary(long long s[]) {
    long long result = 0;
    for (int i = 0; i < 7; i++) {
        signature(i, s[i]);
        add(result, s[i]);
    }
    cout << "FINAL = " << result << '\n';
}

// Run the requested part, calculating its prerequisites quietly.
void run(int id, int cmd, char target[]) {
    int p[13], t[18], row[18], col[18], h[16][22], rain[16][22], water[52] = {},
                                                                 a[8][8] = {};
    char code[18][7], kind[16][22] = {}, basin[16][22];
    long long d[18], s[7] = {};
    bool all = cmd == 10, both = all || cmd == 11;
    parameters(id, p, s[0], all || cmd == 0);
    if (all || cmd == 0)
        signature(0, s[0]);
    if (cmd == 0)
        return;
    int n = p[0];
    long long total = people(id, n, code, t, row, col, d, s[1], all || cmd == 1);
    if (all || cmd == 1)
        signature(1, s[1]);
    if (cmd == 7) {
        findCode(n, code, target);
        return;
    }
    if (both || cmd == 2)
        share(n, t, d, total * p[1] / 100, p[2], s[2], all || cmd == 2);
    if (all || cmd == 2)
        signature(2, s[2]);
    if (both || cmd == 3)
        tanker(id, p[3], p[4], s[3], all || cmd == 3);
    if (all || cmd == 3)
        signature(3, s[3]);
    int count = 0;
    if (both || cmd == 4 || cmd == 6) {
        terrain(id, p, h, kind, rain);
        count = solveMap(p[5], p[6], p[8], h, kind, rain, basin, water, s[4],
                         all || cmd == 4, false);
    }
    if (all || cmd == 4)
        signature(4, s[4]);
    if (both || cmd == 5) {
        network(id, p[11], a);
        pipes(p[11], a, p[12], s[5], all || cmd == 5);
    }
    if (all || cmd == 5)
        signature(5, s[5]);
    if (both || cmd == 6) {
        sms(id, p[5], p[6], basin, s[6], all || cmd == 6);
        supply(p, basin, count, water, row, col, code, d, s[6], all || cmd == 6);
    }
    if (all || cmd == 6)
        signature(6, s[6]);
    if (both)
        summary(s);
}

// Look up a command name and return its menu number.
int command(char word[]) {
    const char names[][12] = {"PARAMS", "PEOPLE", "SHARE", "TANKER",  "MAP",
                              "PIPES",  "REPORT", "FIND",  "TESTMAP", "TESTPIPES",
                              "ALL",    "SIGN",   "ID",    "HELP",    "QUIT"};
    for (int i = 0; i < 15; i++)
        if (compare(word, names[i]) == 0)
            return i;
    return -1;
}

// Check arguments, update the ID and dispatch the requested command.
void execute(int cmd, int count, char w[][101], int &id) {
    if (cmd < 0) {
        cout << "ERROR: unknown command\n";
        return;
    }
    if (id < 0 && cmd < 12) {
        cout << "ERROR: give ID first\n";
        return;
    }
    int need = 1;
    if (cmd == 7 || cmd == 12)
        need = 2;
    if (cmd == 8 || cmd == 9)
        need = 3;
    if (count < need) {
        cout << "ERROR: missing value\n";
        return;
    }
    int x = 0, y = 0;
    if (need >= 2 && cmd != 7)
        x = number(w[1]);
    if (need == 3)
        y = number(w[2]);
    if (x < 0 || y < 0) {
        cout << "ERROR: bad number\n";
        return;
    }
    switch (cmd) {
    case 12:
        if (x > 999999) {
            cout << "ERROR: ID must be from 0 to 999999\n";
            return;
        }
        id = x;
        run(id, 0, w[0]);
        break;
    case 13:
        cout << "ID n | PARAMS | PEOPLE | SHARE | TANKER | MAP | PIPES | REPORT\nFIND code "
                "| TESTMAP r c | TESTPIPES n m | ALL | SIGN | HELP | QUIT\n";
        break;
    case 8:
        testMap(x, y, id % 8);
        break;
    case 9:
        testPipes(x, y);
        break;
    default:
        run(id, cmd, w[1]);
    }
}

// Read commands until QUIT or end of input and return success.
int main() {
    cout << "KAREZ-26 by Moiz ur Rehman, CMS ID 601179\n";
    int id = -1;
    char w[51][101];
    while (true) {
        int count = readWords(w);
        if (count < 0)
            break;
        if (!count)
            continue;
        int cmd = command(w[0]);
        if (cmd == 14)
            break;
        execute(cmd, count, w, id);
    }
    return 0;
}

