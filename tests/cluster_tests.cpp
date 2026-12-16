#include "strata/cluster.hpp"
#include <iostream>
#include <utility>
using namespace strata;

void require(bool value) {
    if (!value) throw std::runtime_error("test assertion failed");
}
template<class E, class F> void rejects(F f) {
    try { f(); } catch (const E&) { return; }
    throw std::runtime_error("expected exception");
}
int main() {
    const std::vector<Vec3> p{{0,0,0},{1,0,0},{1,1,0},{0,1,0}};
    const std::vector<Triangle> t{{{0,1,2},0},{{0,2,3},0},{{0,1,2},1}};
    auto c = partition(p,t,4,2);
    require(c.size()==2 && c[0].vertices.size()==4 && c[0].triangles.size()==2);
    require(c[0].min==Vec3{0,0,0} && c[0].max==Vec3{1,1,0});
    std::size_t n=0;
    for (const auto& cluster:c) for (const auto& tri:cluster.triangles) {
        require(cluster.material==t[n].material);
        for (int i=0;i<3;++i) require(cluster.vertices.at(tri[i])==t[n].vertices[i]);
        ++n;
    }
    require(n==t.size());
    require(partition(p,t,3,124).size()==3);
    require(partition(p,t,64,1).size()==3);
    require(partition(p,{}).empty());
    require(partition(p,{{{0,0,1},0}},3,1)[0].vertices.size()==2);
    rejects<std::invalid_argument>([&]{partition(p,t,2,1);});
    rejects<std::invalid_argument>([&]{partition(p,t,64,0);});
    rejects<std::out_of_range>([&]{partition(p,{{{0,1,9},0}});});
    auto bad=p; bad[0][0]=std::numeric_limits<float>::infinity();
    rejects<std::invalid_argument>([&]{partition(bad,t);});
    std::cout<<"Cluster reference checks passed\n";
}
