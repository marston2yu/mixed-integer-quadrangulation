#ifndef MESHING_PLAYGROUND_READ_FIELD_H
#define MESHING_PLAYGROUND_READ_FIELD_H
#include <Eigen/Core>
#include <string>

namespace io {
void read_field(const std::string &filename,
                Eigen::MatrixXd &PD1,
                Eigen::MatrixXd &PD2);
}
#endif // MESHING_PLAYGROUND_READ_FIELD_H
