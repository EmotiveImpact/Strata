#include "strata/lod.hpp"
#include <iostream>
using namespace strata;
void require(bool b) { if (!b) throw std::runtime_error("LOD assertion failed"); }
template<class F> void rejects(F f) {
    try { f(); } catch (const std::invalid_argument&) { return; }
    throw std::runtime_error("expected invalid_argument");
}
int main() {
    std::vector<LodNode> n{
        {{0,0,0},{2,1,1},1,{1,2}},
        {{0,0,0},{1,1,1},0.1,{3,4}},
        {{1,0,0},{2,1,1},0,{}},
        {{0,0,0},{0.5f,1,1},0,{}},
        {{0.5f,0,0},{1,1,1},0,{}}
    };
    View v; v.position={0,0,1000};
    require(select_cut(n,0,v)==std::vector<std::size_t>{0});
    v.position={0,0,100};
    require(select_cut(n,0,v)==(std::vector<std::size_t>{1,2}));
    v.position={0,0,0};
    require(select_cut(n,0,v)==(std::vector<std::size_t>{3,4,2}));
    v.position={0,0,100}; v.pixel_threshold=100;
    require(select_cut(n,0,v)==std::vector<std::size_t>{0});
    auto bad=n; bad[0].children={1,1}; rejects([&]{select_cut(bad,0,v);});
    bad=n; bad[1].children={0}; rejects([&]{select_cut(bad,0,v);});
    bad=n; bad[0].children={1}; rejects([&]{select_cut(bad,0,v);});
    bad=n; bad[1].error=2; rejects([&]{select_cut(bad,0,v);});
    bad=n; bad[1].max[0]=3; rejects([&]{select_cut(bad,0,v);});
    bad=n; bad[0].error=std::numeric_limits<double>::quiet_NaN(); rejects([&]{select_cut(bad,0,v);});
    v.viewport_height=0; rejects([&]{select_cut(n,0,v);});
    std::cout<<"LOD tree reference checks passed\n";
}
