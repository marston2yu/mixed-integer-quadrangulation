#define DEBUG
#include <CLI/CLI.hpp>
#include <Eigen/Core>
#include <directional/principal_matching.h>
#include <directional/read_singularities.h>
#include <filesystem>
#include <igl/copyleft/comiso/miq.h>
#include <igl/cut_mesh_from_singularities.h>
#include <igl/edges.h>
#include <igl/opengl/glfw/Viewer.h>
#include <igl/read_triangle_mesh.h>
#include <igl/writeOBJ.h>
#include <iostream>

#include "../src/constraint_util.h"
#include "../src/global_macro.h"
#include "../src/index_mask_converter.h"
#include "../src/read_edge.h"
#include "../src/read_field.h"
#include "../src/read_match.h"
#include "../src/visualize_utils.h"

using namespace Eigen;
using namespace std;
using namespace io;
using namespace util;
namespace fs = std::filesystem;
typedef std::unique_ptr<igl::opengl::glfw::Viewer> ViewerPtr;
const Eigen::MatrixXd BASE_COLOR =
        (Eigen::MatrixXd(1, 3) << 0.8, 0.8, 0.9).finished();

int main(int argc, char **argv) {
    // Parse input.
    const string program_name = "miq";
    CLI::App app{program_name};
    app.allow_extras();
    string object_name;
    string data_dir;
    double gradient_size;
    int stiffen_iter;
    double soft_penalty;
    bool doRound = false; // control feature alignment rounding.
    bool disable_vis = false;
    app.add_option("--object", object_name, "object name.")->required();
    app.add_option("--input-dir", data_dir, "data directory.")
            ->default_val(DATA_PATH);
    app.add_option("--gradient-size",
                   gradient_size,
                   "gradient size(the bigger, the denser).")
            ->default_val(50.0);
    app.add_option("--stiffen-iter", stiffen_iter, "stiffening iter.")
            ->default_val(20);
    app.add_flag("--enable-round,!--disable-round", doRound, "disable round.");
    CLI11_PARSE(app, argc, argv)

    // Read file
    cout << "read object: " + object_name << endl;
    fs::path dir = fs::path(data_dir);

    auto tri_file = dir / (object_name + ".obj");
    MatrixXd V;
    MatrixXi F;
    igl::read_triangle_mesh(tri_file, V, F);
    MatrixXi E;
    igl::edges(F, E);
    cout << "V num: " << V.rows() << ", F num: " << F.rows()
         << ", E num: " << E.rows() << "\n";
    if (V.rows() == 0) return -1;
    auto feat_file = dir / (object_name + ".edge-constraint.ndf");
    MatrixXi feat; // edge in (i,j) format.
    TRY_CATCH_READ(read_edge(feat_file, feat), "No edge constraint.")
    vector<vector<int>> hard_edge_constraint(0);
    auto hard_feat_file = dir / (object_name + ".hard-feat.ndf");
    MatrixXi hard_feat;
    TRY_CATCH_READ(read_edge(hard_feat_file, hard_feat), "No hard constraint.")
    util::ij_to_fi(hard_feat, V, F, hard_edge_constraint);
    vector<vector<int>> edge_constraint(0);
    util::ij_to_fi(feat, V, F, edge_constraint);
    cout << "Constraint edge num: " << feat.rows()
         << ", with fi index: " << edge_constraint.size() << "\n";
    Eigen::MatrixXi Match;                     // Per-corner mismatches
    Eigen::MatrixXd PD1, PD2;                  // Combed field
    Eigen::VectorXi is_singular, sing_indices; // Field singularities
    Eigen::MatrixXi Seams;                     // Per corner seams
    VectorXi sing_vertices;
    auto field_file = dir / (object_name + ".field");
    auto match_file = dir / (object_name + ".match");
    auto sing_file = dir / (object_name + ".sing");
    int N = 4;
    io::read_field(field_file, PD1, PD2);
    // Flip the first direction of field. We use a paradigm of Directional
    // library where PD2 is a CCW pi/2 rotation of PD1. However, the CoMiSo
    // solver tend to generate an all-flip parameterization. It seems to be a
    // bug. A simple remedy to this is to flip the first direction of field.
    PD1 = -PD1;
    io::read_match(match_file, Match);
    directional::read_singularities(sing_file, N, sing_vertices, sing_indices);
    util::index_to_mask(V.rows(), sing_vertices, is_singular);
    cout << "Singularity num: " << sing_vertices.size() << "\n";
    // Cut the mesh, duplicating all vertices on the seams
    igl::cut_mesh_from_singularities(V, F, Match, Seams);

    // Compute parameterization.
    cout << "compute parameterization\n";
    double stiffness = 5.0; // useless preserved variable.
    double gamma = 1.0;
    bool direct_round = false;
    bool singularityRound = doRound; // control singular rounding.

    // MIQ parameterization.
    cout << "Gradient size: " << gradient_size << "\n";
    MatrixXd UV;
    MatrixXi FUV;
    igl::copyleft::comiso::miq(V,
                               F,
                               PD1,
                               PD2,
                               Match,
                               is_singular,
                               Seams,
                               UV,
                               FUV,
                               gradient_size,
                               stiffness,
                               direct_round,
                               stiffen_iter,
                               5,
                               false,
                               true,
                               vector<int>(),
                               edge_constraint);
    // Write output
    try {
        fs::path output = OUTPUT_DIR;
        if (!fs::exists(output)) { fs::create_directories(output); }
        string mesh_file = output / (object_name + "_sp.obj");
        MatrixXd CN;
        MatrixXi FN;
        igl::writeOBJ(mesh_file, V, F, CN, FN, UV, FUV);
    } catch (exception e) {
        cout << "Failed to write miq parameterization files." << endl;
    }

    // Plot mesh with grid texture.
    igl::opengl::glfw::Viewer viewer;
    viewer.data().set_mesh(V, F);
    viewer.data().set_uv(UV, FUV);
    viewer.data().show_texture = true;
    viewer.data().show_lines = false;
    viewer.data().set_colors(Eigen::RowVector3d(1, 1, 1));
    // Replace the standard texture with an integer shift invariant texture
    Eigen::Matrix<unsigned char, Eigen::Dynamic, Eigen::Dynamic> texture_R,
            texture_G, texture_B;
    vis::line_texture(texture_R, texture_G, texture_B);
    viewer.data().set_texture(texture_R, texture_B, texture_G);
    viewer.core().align_camera_center(viewer.data().V, viewer.data().F);
    viewer.launch();
}
