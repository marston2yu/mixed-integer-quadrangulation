#include "read_field.h"
#include <cassert>
#include <fstream>
using namespace std;
using namespace Eigen;

void io::read_field(const std::string &filename,
                    Eigen::MatrixXd &PD1,
                    Eigen::MatrixXd &PD2) {
    ifstream f(filename);
    int num;
    f >> num;
    assert(num > 0 && "Error: num <= 0");
    MatrixXd PD(num, 6);
    double val;
    for (int i = 0; i < PD.rows(); ++i) {
        for (int j = 0; j < PD.cols(); ++j) {
            if (!(f >> val)) {
                throw std::runtime_error("Insufficient data in file");
            }
            PD(i, j) = val;
        }
    }

    PD1 = PD.block(0, 0, num, 3);
    PD2 = PD.block(0, 3, num, 3);
}
