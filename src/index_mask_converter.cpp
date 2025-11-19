
#include "index_mask_converter.h"
using namespace std;
using namespace Eigen;

bool util::index_to_mask(int sz, const VectorXi &indices, VectorXi &mask) {
    mask.setZero(sz);
    for (int i = 0; i < indices.size(); ++i) {
        mask(indices(i)) = 1;
    }
    return true;
}

bool util::mask_to_index(const VectorXi &mask, VectorXi &indices) {
    vector<int> tmp;
    for (int i = 0; i < mask.size(); ++i) {
        if (mask(i)) tmp.push_back(i);
    }
    indices = Map<VectorXi>(tmp.data(), tmp.size());
    return true;
}

bool util::index_to_mask(int sz, const vector<int> &indices, vector<int> &mask) {
    mask = vector<int>(sz, 0);
    for (int i = 0; i < indices.size(); ++i) {
        mask[indices[i]] = 1;
    }
    return true;
}

bool util::mask_to_index(const vector<int> &mask, vector<int> &indices) {
    indices.clear();
    for (int i = 0; i < mask.size(); ++i) {
        if (mask[i]) indices.push_back(i);
    }
    return true;
}