
#ifndef MESHING_PLAYGROUND_READ_EDGE_CONSTRAINT_H
#define MESHING_PLAYGROUND_READ_EDGE_CONSTRAINT_H
#include <Eigen/Core>
#include <Eigen/Core>
#include <string>
#include <vector>
#include <igl/PI.h>
namespace io {
/**
 * Read MIQ edge constraint. First line of file should be constraint number, and
 * every line after is a (f, i) edge pair.
 * @param filename
 * @param edge_sel edge in (i, j) format, where i,j is vertex index.
 */
void read_edge(const std::string &filename, Eigen::MatrixXi &edge_constraint);
} // namespace io
#endif // MESHING_PLAYGROUND_READ_EDGE_CONSTRAINT_H
