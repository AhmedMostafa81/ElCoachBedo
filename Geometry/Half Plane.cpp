// ---------- Half Plane Intersection ----------
// Region of a half plane = LEFT side of the directed line p -> p+d
// i.e. points q with cross(d, q-p) >= 0
template<class T>
struct HalfPlane {
    Point<T> p, d;
    HalfPlane() {}
    HalfPlane(Point<T> a, Point<T> b) : p(a), d(b - a) {} // left of a -> b
};

// 4 half planes forming the box [-B, B]^2 (ccw) -- add these so the result is always bounded
template<class T>
vector<HalfPlane<T>> bounding_box(T B){
    return {
        HalfPlane<T>(Point<T>(-B,-B), Point<T>( B,-B)),
        HalfPlane<T>(Point<T>( B,-B), Point<T>( B, B)),
        HalfPlane<T>(Point<T>( B, B), Point<T>(-B, B)),
        HalfPlane<T>(Point<T>(-B, B), Point<T>(-B,-B))
    };
}

// half plane a*x + b*y + c >= 0
HalfPlane<ld> halfplane_from_abc(ld a, ld b, ld c){
    ld n = a*a + b*b;
    fpt p(-a*c/n, -b*c/n);
    return HalfPlane<ld>(p, p + fpt(b, -a));
}

// is point q strictly outside h
template<class T>
bool hp_out(const HalfPlane<T>& h, fpt q){
    return sgn(cross(fpt(h.d.X, h.d.Y), q - fpt(h.p.X, h.p.Y))) < 0;
}

template<class T>
fpt hp_inter(const HalfPlane<T>& a, const HalfPlane<T>& b){
    return line_intersection(a.p, a.p + a.d, b.p, b.p + b.d);
}

// returns vertices of the intersection in ccw order, empty if the region is empty
// O(n log n)
template<class T>
vector<fpt> half_plane_intersection(vector<HalfPlane<T>> H){
    sort(H.begin(), H.end(), [](const HalfPlane<T>& a, const HalfPlane<T>& b){
        bool ha = half(a.d), hb = half(b.d);
        if(ha != hb) return ha < hb;
        return sgn(cross(a.d, b.d)) > 0;
    });
    deque<HalfPlane<T>> dq;
    for(auto& h : H){
        while((int)dq.size() > 1 && hp_out(h, hp_inter(dq[dq.size()-1], dq[dq.size()-2]))) dq.pop_back();
        while((int)dq.size() > 1 && hp_out(h, hp_inter(dq[0], dq[1]))) dq.pop_front();
        if(!dq.empty() && sgn(cross(h.d, dq.back().d)) == 0){
            // parallel to the last one
            if(sgn(dot(h.d, dq.back().d)) < 0) return {};          // opposite directions -> empty
            if(hp_out(h, fpt(dq.back().p.X, dq.back().p.Y))) dq.pop_back(); // h is tighter
            else continue;                                          // h is redundant
        }
        dq.push_back(h);
    }
    while((int)dq.size() > 2 && hp_out(dq[0], hp_inter(dq[dq.size()-1], dq[dq.size()-2]))) dq.pop_back();
    while((int)dq.size() > 2 && hp_out(dq.back(), hp_inter(dq[0], dq[1]))) dq.pop_front();
    if((int)dq.size() < 3) return {};
    vector<fpt> res;
    int n = (int)dq.size();
    for(int i=0; i<n; i++) res.push_back(hp_inter(dq[i], dq[(i+1)%n]));
    return res;
}


void go(){
  vector<HalfPlane<pt>> H = bounding_box<ll>(1e9);   // or <ld> with fpt
  H.push_back(HalfPlane<pt>(pt(0,0), pt(4,0)));      // keep the left of (0,0)->(4,0)
  H.push_back(HalfPlane<pt>(pt(4,0), pt(0,4)));
  auto poly = half_plane_intersection(H);            // vector<fpt>, ccw
  ld area2 = poly.empty() ? 0 : polygon_2area(poly); // works with your template directly
}
