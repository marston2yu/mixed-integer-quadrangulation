#include "read_face_constraint.h"
#include <boost/algorithm/string/classification.hpp>
#include <boost/algorithm/string/split.hpp>
#include <boost/algorithm/string/trim.hpp>
#include <iostream>
#include <mini/ini.h>
#include <vector>
using namespace std;
using namespace Eigen;

void io::read_face_constraint(const string &filename,
                              VectorXi &indices,
                              VectorXd &values) {
    indices.resize(0);
    values.resize(0);
    mINI::INIFile file(filename);
    mINI::INIStructure ini;

    file.read(ini);
    int constraint_num = std::stoi(ini["Information"]["Constraints"]);
    if (constraint_num == 0) return;
    std::string constraint_index = ini["Constraints"]["indices"];
    boost::trim_if(constraint_index, boost::is_any_of(";\""));
    std::string constraint_values = ini["Constraints"]["values"];
    boost::trim_if(constraint_values, boost::is_any_of(";\""));

    std::vector<std::string> v1, v2;
    boost::split(v1,
                 constraint_index,
                 boost::is_any_of(";"),
                 boost::token_compress_on);
    boost::split(v2,
                 constraint_values,
                 boost::is_any_of(";"),
                 boost::token_compress_on);
    assert(v1.size() == v2.size() && v1.size() == constraint_num);

    indices.resize(v1.size()); // constraint index
    for (int i = 0; i < indices.size(); i++) { indices[i] = std::stoi(v1[i]); }
    values.resize(v2.size());  // constraint value
    for (int i = 0; i < values.size(); i++) { values[i] = std::stod(v2[i]); }
}
