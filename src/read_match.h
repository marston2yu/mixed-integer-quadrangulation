#ifndef MESHING_PLAYGROUND_READ_MATCH_H
#define MESHING_PLAYGROUND_READ_MATCH_H
#include <Eigen/Core>
#include <string>

namespace io {
void read_match(const std::string &filename, Eigen::MatrixXi &Match);
}
#endif // MESHING_PLAYGROUND_READ_MATCH_H
