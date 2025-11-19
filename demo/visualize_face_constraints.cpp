#define DEBUG
#include <CLI/CLI.hpp>
#include <Eigen/Core>
#include <igl/avg_edge_length.h>
#include <igl/barycenter.h>
#include <igl/local_basis.h>
#include <igl/opengl/glfw/Viewer.h>
#include <igl/read_triangle_mesh.h>
#include <igl/rotate_vectors.h>
#include <igl/slice.h>
#include <igl/slice_into.h>
#include <iostream>

#include "../src/read_face_constraint.h"
using namespace Eigen;
using namespace std;
typedef std::unique_ptr<igl::opengl::glfw::Viewer> ViewerPtr;
const Eigen::MatrixXd BASE_COLOR =
        (Eigen::MatrixXd(1, 3) << 0.8, 0.8, 0.9).finished();
const Eigen::Vector4f BACKGROUND_COLOR{1., 1., 1., 1.};

int main(int argc, char **argv) {
    // parse input.
    const string program_name = "visualize face constraints";
    CLI::App app{program_name};
    string mesh_file;
    string constraint_file;
    app.add_option("--mesh", mesh_file)->default_val("fandisk_tri.off");
    app.add_option("--constraint", constraint_file)
            ->default_val("fandisk_tri.off.ndf");
    CLI11_PARSE(app, argc, argv)

    // read file
    MatrixXd V;
    MatrixXi F;
    auto tri_file = string(DATA_PATH) + '/' + mesh_file;
    igl::read_triangle_mesh(tri_file, V, F);
    auto ndf_file = string(DATA_PATH) + '/' + constraint_file;
    VectorXi indices;

    VectorXd values;
    io::read_face_constraint(ndf_file, indices, values);

    // parse directional constraint as line segment
    MatrixXd BC;
    igl::barycenter(V, F, BC);
    MatrixXd B1, B2, N;
    igl::local_basis(V, F, B1, B2, N);

    MatrixXd V0, V2, E_dir;
    igl::slice(V,
               static_cast<VectorXi>(F.col(0)),
               (VectorXi(3) << 0, 1, 2).finished(),
               V0); // explicit cast because slice is a template function and
    // only specific signature is declared.
    igl::slice(V,
               static_cast<VectorXi>(F.col(2)),
               (VectorXi(3) << 0, 1, 2).finished(),
               V2);
    E_dir = V2 - V0; // base of each direction is edge v0->v2.

    VectorXd Rotation = VectorXd::Zero(F.rows()); // rotation per-face in
    // radius.
    igl::slice_into(values, indices, Rotation);
    MatrixXd Constraint_dir =
            igl::rotate_vectors(E_dir, Rotation, B1, B2); // constraint
    // direction vector.
    Constraint_dir.rowwise().normalize();

    double avg_len = igl::avg_edge_length(V, F);
    MatrixXd P1 = BC - 0.25 * avg_len * Constraint_dir;
    MatrixXd P2 = BC + 0.25 * avg_len * Constraint_dir;

    MatrixXd P1_sel, P2_sel;
    igl::slice(P1, indices, (VectorXi(3) << 0, 1, 2).finished(), P1_sel);
    igl::slice(P2, indices, (VectorXi(3) << 0, 1, 2).finished(), P2_sel);

    // visualization
    auto viewer = ViewerPtr(new igl::opengl::glfw::Viewer);
    viewer->data().set_mesh(V, F);
    viewer->data().show_lines = false;
    viewer->data().face_based = true;
    viewer->data().set_colors(BASE_COLOR);
    viewer->core().background_color = BACKGROUND_COLOR;
    viewer->core().set_rotation_type(
            igl::opengl::ViewerCore::ROTATION_TYPE_TRACKBALL);
    MatrixXd line_color = (MatrixXd(1, 3) << 1., 0., 0.).finished();
    viewer->data().add_edges(P1_sel, P2_sel, line_color);
    viewer->data().line_width = 4.0f;
    string window_name = "visualize face constraints: " + mesh_file;
    viewer->launch(true, false, window_name);
}
