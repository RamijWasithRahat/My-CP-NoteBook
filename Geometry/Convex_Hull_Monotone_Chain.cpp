#include <bits/stdc++.h>
using namespace std;

struct pt
{
    double x, y;
};

int orientation(pt a, pt b, pt c)
{
    double v = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);

    if (v < 0)
        return -1;
    if (v > 0)
        return 1;
    return 0;
}

bool cw(pt a, pt b, pt c, bool include_collinear)
{
    int o = orientation(a, b, c);
    return o < 0 || (include_collinear && o == 0);
}

bool ccw(pt a, pt b, pt c, bool include_collinear)
{
    int o = orientation(a, b, c);
    return o > 0 || (include_collinear && o == 0);
}

void convex_hull(vector<pt> &a, bool include_collinear = false)
{
    sort(a.begin(), a.end(), [](pt p, pt q)
         { return tie(p.x, p.y) < tie(q.x, q.y); });

    a.erase(unique(a.begin(), a.end(), [](pt p, pt q)
                   { return p.x == q.x && p.y == q.y; }),
            a.end());

    int n = static_cast<int>(a.size());
    if (n <= 1)
        return;

    pt p1 = a.front();
    pt p2 = a.back();
    vector<pt> up{p1}, down{p1};

    for (int i = 1; i < n; i++)
    {
        pt p = a[i];

        if (i == n - 1 || cw(p1, p, p2, include_collinear))
        {
            while (up.size() >= 2 &&
                   !cw(up[up.size() - 2], up.back(), p, include_collinear))
            {
                up.pop_back();
            }
            up.push_back(p);
        }

        if (i == n - 1 || ccw(p1, p, p2, include_collinear))
        {
            while (down.size() >= 2 &&
                   !ccw(down[down.size() - 2], down.back(), p, include_collinear))
            {
                down.pop_back();
            }
            down.push_back(p);
        }
    }

    if (include_collinear && up.size() == a.size())
    {
        reverse(a.begin(), a.end());
        return;
    }

    a = move(up);

    for (int i = static_cast<int>(down.size()) - 2; i > 0; i--)
    {
        a.push_back(down[i]);
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n) || n < 0)
        return 0;

    vector<pt> points(n);
    for (pt &p : points)
    {
        cin >> p.x >> p.y;
    }

    convex_hull(points);

    cout << points.size() << endl;
    cout << setprecision(17);
    for (const pt &p : points)
    {
        cout << p.x << ' ' << p.y << endl;
    }
}