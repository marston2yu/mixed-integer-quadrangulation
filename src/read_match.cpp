
#include "read_match.h"
#include <cassert>
#include <fstream>
using namespace std;
using namespace Eigen;

void io::read_match(const std::string &filename, Eigen::MatrixXi &Match) {
    ifstream f(filename);
    int num;
    f >> num;

    Match.resize(num, 3);
    int val;
    for (int i = 0; i < Match.rows(); ++i) {
        for (int j = 0; j < Match.cols(); ++j) {
            if (!(f >> val)) {
                throw std::runtime_error("Insufficient data in file");
            }
            Match(i, j) = val;
        }
    }
}
