# Pins every dependency enzo builds from source, one version, url and hash each.
# Keep the Flatpak manifest in step, since it pins the same set in its own
# syntax.

# Qt is downloaded as an official prebuilt, so it carries a version but no
# archive.
set(ENZO_QT_VERSION 6.12.1)
# Pins a commit since no release reads the Qt 6.12 layout for Windows yet.
set(ENZO_AQTINSTALL_COMMIT 4c759852b1108cc801d8e24979136b895b5155d4)

set(ENZO_TBB_VERSION 2023.2.0)
set(ENZO_TBB_URL
    https://github.com/uxlfoundation/oneTBB/archive/refs/tags/v${ENZO_TBB_VERSION}.tar.gz)
set(ENZO_TBB_SHA256
    80cb62e62defeee67ea1885a6f72d97ac81404f8fde9cded62fb51524808a30c)

# The cmake archive, which carries every library's sources already checked out.
# The plain boost archive expects the b2 bootstrap instead.
set(ENZO_BOOST_VERSION 1.88.0)
set(ENZO_BOOST_URL
    https://github.com/boostorg/boost/releases/download/boost-${ENZO_BOOST_VERSION}/boost-${ENZO_BOOST_VERSION}-cmake.tar.xz)
set(ENZO_BOOST_SHA256
    f48b48390380cfb94a629872346e3a81370dc498896f16019ade727ab72eb1ec)

set(ENZO_EIGEN_VERSION 5.0.1)
set(ENZO_EIGEN_URL
    https://gitlab.com/libeigen/eigen/-/archive/${ENZO_EIGEN_VERSION}/eigen-${ENZO_EIGEN_VERSION}.tar.gz)
set(ENZO_EIGEN_SHA256
    e9c326dc8c05cd1e044c71f30f1b2e34a6161a3b6ecf445d56b53ff1669e3dec)

set(ENZO_GLM_VERSION 1.0.3)
set(ENZO_GLM_URL
    https://github.com/g-truc/glm/archive/refs/tags/${ENZO_GLM_VERSION}.tar.gz)
set(ENZO_GLM_SHA256
    6775e47231a446fd086d660ecc18bcd076531cfedd912fbd66e576b118607001)

set(ENZO_ARGPARSE_VERSION 3.2)
set(ENZO_ARGPARSE_URL
    https://github.com/p-ranav/argparse/archive/refs/tags/v${ENZO_ARGPARSE_VERSION}.tar.gz)
set(ENZO_ARGPARSE_SHA256
    9dcb3d8ce0a41b2a48ac8baa54b51a9f1b6a2c52dd374e28cc713bab0568ec98)

set(ENZO_MANIFOLD_VERSION 3.5.2)
set(ENZO_MANIFOLD_URL
    https://github.com/elalish/manifold/archive/refs/tags/v${ENZO_MANIFOLD_VERSION}.tar.gz)
set(ENZO_MANIFOLD_SHA256
    35cb5e0d78882f461ec39b17d8f09c2aceca761356f3ce948e3f3908289b8f2e)

set(ENZO_FASTNOISE2_VERSION 1.1.1)
set(ENZO_FASTNOISE2_URL
    https://github.com/Auburn/FastNoise2/archive/refs/tags/v${ENZO_FASTNOISE2_VERSION}.tar.gz)
set(ENZO_FASTNOISE2_SHA256
    e460592c32e9b1a2cf6e6f6aea5e16c9fe23c68bd185adb315202a5a993656b9)

# Pins a commit since no release tag is newer than 2024. Clones the repository
# since the source archive leaves out the submodules DiligentCore builds from.
set(ENZO_DILIGENT_CORE_REPOSITORY https://github.com/DiligentGraphics/DiligentCore.git)
set(ENZO_DILIGENT_CORE_COMMIT 18bfa7b7563a0ef5b5fe074d37c2e8304100e965)

# Pins the commits of the same week as DiligentCore, for the same reasons.
set(ENZO_DILIGENT_TOOLS_REPOSITORY https://github.com/DiligentGraphics/DiligentTools.git)
set(ENZO_DILIGENT_TOOLS_COMMIT 9b278406f118e059f17a8cd5616254c6d1eee237)
set(ENZO_DILIGENT_FX_REPOSITORY https://github.com/DiligentGraphics/DiligentFX.git)
set(ENZO_DILIGENT_FX_COMMIT ce25b71ea71f1d6cdc2eda73ebf01229c7b19cce)

set(ENZO_YAML_CPP_VERSION 0.9.0)
set(ENZO_YAML_CPP_URL
    https://github.com/jbeder/yaml-cpp/archive/refs/tags/yaml-cpp-${ENZO_YAML_CPP_VERSION}.tar.gz)
set(ENZO_YAML_CPP_SHA256
    25cb043240f828a8c51beb830569634bc7ac603978e0f69d6b63558dadefd49a)

set(ENZO_CATCH2_VERSION 3.8.1)
set(ENZO_CATCH2_URL
    https://github.com/catchorg/Catch2/archive/refs/tags/v${ENZO_CATCH2_VERSION}.tar.gz)
set(ENZO_CATCH2_SHA256
    18b3f70ac80fccc340d8c6ff0f339b2ae64944782f8d2fca2bd705cf47cadb79)

# daslang, cereal and icecream-cpp are vendored under extern, so their versions
# are the submodule commits rather than entries here.
