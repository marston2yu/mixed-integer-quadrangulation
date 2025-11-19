//
// Modify from libigl 505
//

#ifndef VISUALIZE_UTILS_H
#define VISUALIZE_UTILS_H
#include <Eigen/Core>

namespace vis
{
    // Create a texture that hides the integer translation in the parametrization
    void line_texture(Eigen::Matrix<unsigned char, Eigen::Dynamic, Eigen::Dynamic>& texture_R,
                      Eigen::Matrix<unsigned char, Eigen::Dynamic, Eigen::Dynamic>& texture_G,
                      Eigen::Matrix<unsigned char, Eigen::Dynamic, Eigen::Dynamic>& texture_B);
}

#endif //VISUALIZE_UTILS_H
