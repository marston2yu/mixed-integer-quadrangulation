
#include "read_edge.h"
#include <fstream>
using namespace std;
using namespace Eigen;

void io::read_edge(const string &filename, MatrixXi &edge_constraint) {
    ifstream f(filename);
    int num;
    f >> num;
    vector<int> edge_selected;
    int val;
    while (f >> val) { edge_selected.push_back(val); }
    assert(edge_selected.size() == num * 2);
    edge_constraint =
            Map<MatrixXi, Unaligned, Stride<1, 2>>(edge_selected.data(),
                                                   edge_selected.size() / 2,
                                                   2);
}
