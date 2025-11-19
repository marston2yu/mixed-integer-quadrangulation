#ifndef MESHING_PLAYGROUND_READ_FACE_CONSTRAINT_H
#define MESHING_PLAYGROUND_READ_FACE_CONSTRAINT_H
#include <Eigen/Core>
#include <string>

namespace io {
/**
 * read face constraint from .ndf file.
 * @param filename .ndf file.
 * @param indices face index.
 * @param values rotation angle (rad) with respect to reference edge (v0v2),
 * note this is a CW direction in a facet.
 */
void read_face_constraint(const std::string &filename,
                          Eigen::VectorXi &indices,
                          Eigen::VectorXd &values);
} // namespace io

#endif // MESHING_PLAYGROUND_READ_FACE_CONSTRAINT_H
