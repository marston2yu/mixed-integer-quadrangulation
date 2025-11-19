
#include "constraint_util.h"
#include <igl/PI.h>
#include <igl/rotate_vectors.h>
#include <igl/slice.h>
// #include <pmp/algorithms/numerics.h>
#include <set>
// reference start/end index.
#define VS 0
#define VE 2
using namespace Eigen;
using namespace std;
// using namespace pmp;

void util::vector_to_angle(const VectorXi &CI,
                           const MatrixXd &C,
                           const MatrixXd &V,
                           const MatrixXi &F,
                           const MatrixXd &N,
                           VectorXd &CV) {
    MatrixXd v0, v2;
    igl::slice(V,
               static_cast<VectorXi>(F.col(VS)),
               (VectorXi(3) << 0, 1, 2).finished(),
               v0);
    igl::slice(V,
               static_cast<VectorXi>(F.col(VE)),
               (VectorXi(3) << 0, 1, 2).finished(),
               v2);
    MatrixXd v0sel, v2sel;
    igl::slice(v0, CI, (VectorXi(3) << 0, 1, 2).finished(), v0sel);
    igl::slice(v2, CI, (VectorXi(3) << 0, 1, 2).finished(), v2sel);
    MatrixXd Ref = v2sel - v0sel;
    assert(Ref.rows() == C.rows());
    assert(CI.rows() == C.rows() && F.rows() == N.rows());
    MatrixXd N_sel;
    igl::slice(N, CI, (VectorXi(3) << 0, 1, 2).finished(), N_sel);
    CV.resize(C.rows());
    for (int i = 0; i < C.rows(); ++i) {
        Vector3d refi = Ref.row(i).normalized();
        Vector3d veci = C.row(i).normalized();
        Vector3d n = N_sel.row(i).normalized();
        double d = refi.dot(veci);
        double a = d < -1.0 ? 0 : (d > 1.0 ? igl::PI : acos(d));
        CV(i) = a;
        Vector3d c = refi.cross(veci).normalized();
        if (c.norm() > 1e-10 && c.dot(n) < 0) { CV(i) = -CV(i); }
    }
}

void util::angle_to_vector(const VectorXi &CI,
                           const VectorXd &CV,
                           const MatrixXd &V,
                           const MatrixXi &F,
                           const MatrixXd &B1,
                           const MatrixXd &B2,
                           MatrixXd &C) {
    if (CI.size() == 0) return;
    assert(CI.size() == CV.size());
    MatrixXd V_sel1, V_sel2, edge_vector;
    VectorXi vertices1 = F.col(VS), vertices2 = F.col(VE);
    igl::slice(V, vertices1, (VectorXi(3) << 0, 1, 2).finished(), V_sel1);
    igl::slice(V, vertices2, (VectorXi(3) << 0, 1, 2).finished(), V_sel2);
    edge_vector = (V_sel2 - V_sel1).rowwise().normalized();

    MatrixXd sel_edge_vec(CI.size(), 3);
    igl::slice(edge_vector,
               CI,
               (VectorXi(3) << 0, 1, 2).finished(),
               sel_edge_vec);
    MatrixXd B1sel, B2sel;
    igl::slice(B1, CI, (VectorXi(3) << 0, 1, 2).finished(), B1sel);
    igl::slice(B2, CI, (VectorXi(3) << 0, 1, 2).finished(), B2sel);
    C = igl::rotate_vectors(sel_edge_vec, CV, B1sel, B2sel);
    C.rowwise().normalize();
}

void util::ij_to_fi(const MatrixXi &EC,
                    const MatrixXd &V,
                    const MatrixXi &F,
                    vector<vector<int>> &edges) {
    map<pair<int, int>, int> is_sel;
    // pmp::SurfaceMesh mesh;
    // pmp::matrices_to_mesh(V, F, mesh);
    // auto is_sel = mesh.edge_property<bool>("e:sel");
    for (const auto &r : EC.rowwise()) {
        // auto e = mesh.find_edge(Vertex(r(0)), Vertex(r(1)));
        is_sel[make_pair(r(0), r(1))] = true;
        is_sel[make_pair(r(1), r(0))] = true;
    }
    for (int f = 0; f < F.rows(); ++f) {
        for (int i = 0; i < F.cols(); ++i) {
            auto v0 = F(f, i);
            auto v1 = F(f, (i + 1) % 3);
            // auto e = mesh.find_edge(Vertex(v0), Vertex(v1));
            if (is_sel[make_pair(v0, v1)]) edges.push_back({f, i});
        }
    }
    // mesh.remove_edge_property(is_sel);
}

void util::fi_to_ij(const vector<std::vector<int>> &edges,
                    const MatrixXi &F,
                    MatrixXi &EC) {
    set<vector<int>> res;
    for (const auto &p : edges) {
        int v0 = F(p[0], p[1]);
        int v1 = F(p[0], (p[1] + 1) % 3);
        if (!res.count({v1, v0})) res.insert({v0, v1});
    }
    EC.resize(res.size(), 2);
    int cnt = 0;
    for (const auto &p : res) { EC.row(cnt++) = Vector2i(p[0], p[1]); }
}
