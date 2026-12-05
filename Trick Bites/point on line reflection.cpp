// Reflection trick: shortest path A -> touch a line -> B (A, B strictly on the same side).
// Reflect B across the line ax+by+c=0; the answer is |A - B'|. (t <= 1e4, coordinates <= 1e4)
#include <cassert>
#include <bits/stdc++.h>
using ll = long long;
using ld = long double;
using namespace std;
template<class T>
using Point = complex<T>;
using pt = Point<ll>;
using fpt = Point<ld>;

#define X real()
#define Y imag()

template<class T>
T dot(Point<T> a, Point<T> b) {
    return (conj(a) * b).X;
}

template<class T>
T cross(Point<T> a, Point<T> b) {
    return (conj(a) * b).Y;
}

template<class T>
ld mag(Point<T> p){
    return hypot((ld)p.X, (ld)p.Y);
}

template<class T>
fpt projection_point_line(Point<T> p, Point<T> a, Point<T> b){
    T num = dot(b-a, p-a);
    T den = dot(b-a, b-a);
    ld t = (ld)num/den;
    ld x = a.X + t*(b.X-a.X);
    ld y = a.Y + t*(b.Y-a.Y);
    return fpt(x, y);
}

// reflection of point p across the line through a and b (a != b)
template<class T>
fpt reflect_point_line(Point<T> p, Point<T> a, Point<T> b){
    fpt proj = projection_point_line(p, a, b);
    return 2.0L * proj - fpt(p.X, p.Y);
}

// gives you two points from the line ax + by + c = 0
pair<fpt, fpt> line_to_points(ld a, ld b, ld c){
    ld norm = a*a + b*b;
    fpt p1(-a*c/norm, -b*c/norm);
    fpt p2 = p1 + fpt(-b, a);
    return {p1, p2};
}

void go() {
    fpt p1, p2;
    int x, y;
    int a, b, c;
    cin >> a >> b >> c;
    auto [l1, l2] = line_to_points(a, b, c);
    cin >> x >> y;
    p1 = fpt(x, y);
    cin >> x >> y;
    p2 = fpt(x, y);
    p2 = reflect_point_line(p2, l1, l2);
    p1 -= p2;
    cout << fixed << setprecision(7) << mag(p1) << '\n';
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int tc = 1;
    cin >> tc;
    while (tc--){
        go();
    }
}
