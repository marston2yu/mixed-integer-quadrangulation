
#ifndef MESHING_PLAYGROUND_INDEX_MASK_CONVERTER_H
#define MESHING_PLAYGROUND_INDEX_MASK_CONVERTER_H
#include <Eigen/Core>
#include <vector>

namespace util {
bool index_to_mask(int sz,
                   const Eigen::VectorXi &indices,
                   Eigen::VectorXi &mask);

bool mask_to_index(const Eigen::VectorXi &mask, Eigen::VectorXi &indices);

bool index_to_mask(int sz,
                   const std::vector<int> &indices,
                   std::vector<int> &mask);

bool mask_to_index(const std::vector<int> &mask, std::vector<int> &indices);
} // namespace util

#endif // MESHING_PLAYGROUND_INDEX_MASK_CONVERTER_H
