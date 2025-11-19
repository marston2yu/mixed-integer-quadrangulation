# Mixed-integer quadrangulation

This project emanated from the requirement of the mixed-integer quadrangulation algorithm that is adopt by many recent study on quad meshing.
The current third-party implementation in libigl(v2.5.0) has two major restrictions:
1. Feature constraints are not fully supported. A single face constraints is used in the tutorial.
2. Mixed-integer solver in the CoMiSo library is not properly configured, resulting in a poor performance comparing to the original paper. The performance crack is obvious when proper feature constraints is enforced.

We fix the above problem by:
1. Fix sparse matrix construction in libigl, please refer to [pull request](https://github.com/libigl/libigl/pull/1601) request.
2. Add support for feature constraint specification.
3. The configuration in [libigl-comiso](https://github.com/libigl/CoMISo) use `Eigen::SimplicialLDLT` for linear presolution for the integer rounding. We configure CoMiSo with SuiteSparse.

## Note on MIQ format.
The MIQ supplementary material contains a ini(.ndf) file for field:
- [Theta] angle-based field. Rotation is based on the edge [v0, v2] in the triangle mesh.
- [Constraints] constraint face index and values.
- [Singularities] singularities index and values.
We write a script for visualizing the face constraint.
```shell
vis --mesh=<mesh file> --constraint=<ndf file>
```
<img src="image/face-constraint.png" width="200px"><img src="image/face-constraint-zoom.png" width="200px">
However, the file does not provide a feature constraint that both the field and the parameterization should be aligned with. A naive option is to use dihedral-angle threshold(like 2/3*pi) to filter these edges and then making neighboring field to align with these edges. The pipeline could be implemented in Directional. The face constraint to generate the field is stored in `<object>.face-constraint.ndf`.

## Requirement
All library is downloaded and configured with cmake.
An additional dynamic library is required. In linux, it could be configured by following:
```shell
sudo apt-get install \
  git \
  build-essential \
  cmake \
  libx11-dev \
  mesa-common-dev libgl1-mesa-dev libglu1-mesa-dev \
  libxrandr-dev \
  libxi-dev \
  libxmu-dev \
  libblas-dev \
  libxinerama-dev \
  libxcursor-dev \
  libsuitesparse-dev
```
The optional `mold` linker could be installed to accelerate linking process:
```shell
sudo apt install mold
```
## Usage
```shell
miq --object=<object name> --input-dir=<input directory>
```
The input include `.obj, .field, .edge-constraint.ndf, .match, .sing`

The output is a `<object>_sp.obj` with per-wedge parameterization. The QEx could be used for extracting quad mesh.

## Comparison
We compare the performance of SuiteSparse and Eigen implementation. The later could be generate by replacing `build/_deps/libigl-src/cmake/recipes/external/comiso.cmake` with the one in [libigl](https://github.com/libigl/libigl/blob/v2.4.0/cmake/recipes/external/comiso.cmake) and reconfiguring cmake project. Note the sparse problem is fixed in both implementation or an tremendous slow down will occur.

|object|face|constraint edge|Eigen time|**SuiteSparse time**|result|
|---|---|---|---|---|---|
|fandisk|14454|681|11.797|7.180|<img src="image/fandisk.png" width="200px">|
|blockLP|4072|497|8.572|4.575|<img src="image/blockLP.png" width="200px">|
|joint|41808|840|57.862|33.431|<img src="image/joint.png" width="200px">|
|sculpt|7342|384|7.841|4.137|<img src="image/sculpt.png" width="200px">|
|bunny|5792|0|18.713|7.914|<img src="image/bunny.png" width="200px">|

A approximate 45% of acceleration is observed.

## Future Plan
- [ ] Field generation.
- [ ] Flip preventing in parameterization.

## Literature
David Bommes, Henrik Zimmer, and Leif Kobbelt. 2009. Mixed-integer quadrangulation. ACM Trans. Graph. 28, 3, Article 77 (August 2009), 10 pages. https://doi.org/10.1145/1531326.1531383