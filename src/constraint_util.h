
#ifndef MESHING_PLAYGROUND_CONSTRAINT_UTIL_H
#define MESHING_PLAYGROUND_CONSTRAINT_UTIL_H
#include <Eigen/Core>
#include <vector>

namespace util {
/**
 * Convert face constraint from vector to angle.
 * @param CI constraint face index.
 * @param C constraint vector.
 * @param V
 * @param F
 * @param N
 * @param CV constraint angle in rad.
 */
void vector_to_angle(const Eigen::VectorXi &CI,
                     const Eigen::MatrixXd &C,
                     const Eigen::MatrixXd &V,
                     const Eigen::MatrixXi &F,
                     const Eigen::MatrixXd &N,
                     Eigen::VectorXd &CV);

/**
 * Convert face constraint from angle to vector.
 * @param CI constraint face index.
 * @param CV constraint angle in rad.
 * @param V
 * @param F
 * @param B1
 * @param B2
 * @param C constraint vector.
 */
void angle_to_vector(const Eigen::VectorXi &CI,
                     const Eigen::VectorXd &CV,
                     const Eigen::MatrixXd &V,
                     const Eigen::MatrixXi &F,
                     const Eigen::MatrixXd &B1,
                     const Eigen::MatrixXd &B2,
                     Eigen::MatrixXd &C);
/**
 * Convert edge from (i,j) representation to (f,i) representation.
 * @param EC (i,j) edges.
 * @param V
 * @param F
 * @param edges (f,i) edges.
 */
void ij_to_fi(const Eigen::MatrixXi &EC,
              const Eigen::MatrixXd &V,
              const Eigen::MatrixXi &F,
              std::vector<std::vector<int>> &edges);
/**
 * Convert edge from (f, i) to (i, j).
 * @param F
 * @param EC
 */
void fi_to_ij(const std::vector<std::vector<int>> &edges,
              const Eigen::MatrixXi &F,
              Eigen::MatrixXi &EC);
} // namespace util
#endif // MESHING_PLAYGROUND_CONSTRAINT_UTIL_H
