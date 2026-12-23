cmake_minimum_required(VERSION 3.26)

# set vars
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
# set exec names
set(AppExec enzo)
set(TestExec tests)
set(BenchExec bench)
set(CMAKE_AUTORCC ON)

# setup project
project(enzo VERSION 0.6.0)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/versions.cmake)

# Builds the pinned dependencies first, then configures this same project again
# against them.
option(ENZO_SUPERBUILD "Build the pinned dependencies, then enzo against them" ON)
if(ENZO_SUPERBUILD)
    add_subdirectory(superbuild)
    return()
endif()

# Every MSVC build writes a program database, so a crash in a shipped binary
# resolves to function names.
if(MSVC)
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT ProgramDatabase)
    add_link_options(/DEBUG)
    # /DEBUG leaves out dead code removal and identical function folding.
    add_link_options($<$<NOT:$<CONFIG:Debug>>:/OPT:REF>)
    add_link_options($<$<NOT:$<CONFIG:Debug>>:/OPT:ICF>)
endif()

# The installed libraries sit in one directory, so they find each other next to
# themselves. The executable overrides this, since it sits in bin.
set(CMAKE_INSTALL_RPATH "$ORIGIN")

set(ENZO_DEV_LIB_DIR "${CMAKE_BINARY_DIR}/nodes/")
set(ENZO_DEV_NODES_DIR "${CMAKE_SOURCE_DIR}/nodes")

set(ENGINE_SOURCES
    src/Engine/Attribute/Attribute.cpp
    src/Engine/Attribute/Transform.cpp
    src/Engine/Primitives/Primitive.cpp
    src/Engine/Primitives/Mesh.cpp
    src/Engine/Primitives/Camera.cpp
    src/Engine/Primitives/PointLight.cpp
    src/Engine/Selection/PrimPath.cpp
    src/Engine/Core/InstallPaths.cpp
    src/Engine/Core/Path.cpp
    src/Engine/Network/Network.cpp
    src/Engine/Network/NetworkPath.cpp
    src/Engine/Network/NodePacket.cpp
    src/Engine/Network/Node.cpp
    src/Engine/Network/NodeSnapshot.cpp
    src/Engine/Network/NodeImpl.cpp
    src/Engine/Network/NodeLoader.cpp
    src/Engine/Network/NodeManifest.cpp
    src/Engine/Network/NodeTypeTable.cpp
    src/Engine/Network/CookContext.cpp
    src/Engine/NetworkGraph/NetworkGraph.cpp
    src/Engine/Daslang/Runtime.cpp
    src/Engine/Expression/ExpressionContext.cpp
    src/Engine/Expression/ExpressionEngine.cpp
    src/Engine/Script/ScriptEngine.cpp
    src/Engine/Expression/ExpressionFunctions.cpp
    src/Engine/Script/GeometryFunctions.cpp
    src/Engine/Script/PointScript.cpp
    src/Engine/Script/MeshAttributeReader.cpp
    src/Engine/Script/ScriptContext.cpp
    src/Engine/Parameter/Template.cpp
    src/Engine/Parameter/Parameter.cpp
    src/Engine/Parameter/Ramp.cpp
    src/Engine/Parameter/NodeParameter.cpp
    src/Engine/Parameter/Default.cpp
    src/Engine/Parameter/Range.cpp
    src/Engine/Parameter/PrmName.cpp
    src/Engine/Network/NetworkManager.cpp
    src/Engine/Network/UpdateLock.cpp
    src/Engine/UndoRedo/UndoStack.cpp
    src/Engine/Serializer/Serializer.cpp
    src/Engine/Selection/Selection.cpp
    src/Engine/Selection/SelectionComponent.cpp
    src/Engine/Selection/IndexSet.cpp
    src/Engine/GeometryAlgorithms/MeshUtils.cpp
    src/Engine/GeometryAlgorithms/Normals.cpp
    src/Engine/GeometryAlgorithms/MeshShapes.cpp
    src/Engine/GeometryAlgorithms/BooleanUtils.cpp
    src/Engine/GeometryAlgorithms/AttributeTransfer.cpp
    src/Engine/GeometryAlgorithms/AttributeOperation.cpp
    src/Engine/GeometryAlgorithms/PlaneCut.cpp
    src/Engine/GeometryAlgorithms/ObjReader.cpp
    src/Engine/Util/UnionFind.cpp
)

set(ENGINE_INCLUDE_DIRECTORIES
    src
    extern/icecream-cpp/include
    extern/cereal/include
)


# qt
find_package(Qt6 REQUIRED COMPONENTS Core Widgets SvgWidgets Quick Qml QuickControls2 ShaderTools)
qt_standard_project_setup()
ADD_DEFINITIONS(-DQT_NO_KEYWORDS)

# glm
find_package(glm REQUIRED)

# eigen (math)
find_package (Eigen3 REQUIRED NO_MODULE)

# tbb
find_package(TBB REQUIRED COMPONENTS tbb)

find_package(Boost REQUIRED COMPONENTS filesystem system)

# argparse (command line)
find_package(argparse REQUIRED)

# manifold (boolean ops)
find_package(manifold CONFIG REQUIRED)

# FastNoise2 (noise nodes)
find_package(FastNoise2 CONFIG REQUIRED)

# yaml-cpp (node manifests and themes)
include(FetchContent)
FetchContent_Declare(
  yaml-cpp
  URL      ${ENZO_YAML_CPP_URL}
  URL_HASH SHA256=${ENZO_YAML_CPP_SHA256}
)
set(YAML_BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(yaml-cpp)

# DiligentCore (viewport renderer), built with only its Vulkan backend, and
# DiligentFX for its PBR renderer. DiligentFX includes the other modules by
# relative path, so all three sit side by side under their own names.
set(DILIGENT_SOURCE_DIR "${FETCHCONTENT_BASE_DIR}/diligent")
FetchContent_Declare(
  DiligentCore
  GIT_REPOSITORY ${ENZO_DILIGENT_CORE_REPOSITORY}
  GIT_TAG        ${ENZO_DILIGENT_CORE_COMMIT}
  SOURCE_DIR     "${DILIGENT_SOURCE_DIR}/DiligentCore"
)
FetchContent_Declare(
  DiligentTools
  GIT_REPOSITORY ${ENZO_DILIGENT_TOOLS_REPOSITORY}
  GIT_TAG        ${ENZO_DILIGENT_TOOLS_COMMIT}
  SOURCE_DIR     "${DILIGENT_SOURCE_DIR}/DiligentTools"
)
FetchContent_Declare(
  DiligentFX
  GIT_REPOSITORY ${ENZO_DILIGENT_FX_REPOSITORY}
  GIT_TAG        ${ENZO_DILIGENT_FX_COMMIT}
  SOURCE_DIR     "${DILIGENT_SOURCE_DIR}/DiligentFX"
)
set(DILIGENT_NO_OPENGL ON CACHE BOOL "" FORCE)
set(DILIGENT_NO_DIRECT3D11 ON CACHE BOOL "" FORCE)
set(DILIGENT_NO_DIRECT3D12 ON CACHE BOOL "" FORCE)
set(DILIGENT_INSTALL_CORE OFF CACHE BOOL "" FORCE)
set(DILIGENT_INSTALL_TOOLS OFF CACHE BOOL "" FORCE)
set(DILIGENT_INSTALL_FX OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(DiligentCore DiligentTools DiligentFX)
# Builds only the Diligent libraries enzo links against.
foreach(diligentModule diligentcore diligenttools diligentfx)
  set_property(DIRECTORY ${${diligentModule}_SOURCE_DIR} PROPERTY EXCLUDE_FROM_ALL ON)
endforeach()

# daslang (das scripting language), built from the vendored submodule
set(DASLANG_DIR "${CMAKE_SOURCE_DIR}/extern/daslang")

# Trim daslang to the core libraries enzo links against.
set(DAS_TOOLS_DISABLED ON CACHE BOOL "" FORCE)
set(DAS_TESTS_DISABLED ON CACHE BOOL "" FORCE)
set(DAS_TUTORIAL_DISABLED ON CACHE BOOL "" FORCE)
set(DAS_AOT_EXAMPLES_DISABLED ON CACHE BOOL "" FORCE)
set(DAS_TREE_SITTER_DISABLED ON CACHE BOOL "" FORCE)
set(DAS_GLFW_DISABLED ON CACHE BOOL "" FORCE)
set(DAS_AUDIO_DISABLED ON CACHE BOOL "" FORCE)
set(DAS_STDDLG_DISABLED ON CACHE BOOL "" FORCE)
set(DAS_STBIMAGE_DISABLED ON CACHE BOOL "" FORCE)
set(DAS_PUGIXML_DISABLED ON CACHE BOOL "" FORCE)
set(DAS_HV_DISABLED ON CACHE BOOL "" FORCE)
set(DAS_SQLITE_DISABLED ON CACHE BOOL "" FORCE)

# Leaves the global operator new and delete alone. enzoEngine and each node
# library link daslang separately, so its allocation cache cannot own every
# free.
add_compile_definitions(DAS_NO_GLOBAL_NEW_AND_DELETE)

add_subdirectory(${DASLANG_DIR} ${CMAKE_BINARY_DIR}/daslang EXCLUDE_FROM_ALL)

# daslang exposes its public headers only as a private requirement, so the
# include path is added by hand.
list(APPEND ENGINE_INCLUDE_DIRECTORIES ${DASLANG_DIR}/include)

# daslang loads its standard library (daslib) from a folder next to the bin
# directory of the running executable.
set(DAS_DASLIB_DIR "${DASLANG_DIR}/daslib")

# Dev builds stage into build/enzo so the layout mirrors the installed package.
set(ENZO_DEV_STAGE_DIR "${CMAKE_BINARY_DIR}/enzo")

# daslib sits beside the staged bin directory so daslang resolves its standard
# library the same way it does from an install.
file(COPY ${DAS_DASLIB_DIR} DESTINATION ${ENZO_DEV_STAGE_DIR})

# daslang is built without RTTI, so the files that subclass its types match it.
# Otherwise their typeinfo references daslang symbols that were never emitted.
# MSVC writes the full descriptor for a derived class into the file that
# defines it, and turning RTTI off for part of a target trips the link time
# check Boost.TypeIndex plants in every object.
if(NOT MSVC)
    set_source_files_properties(
        src/Engine/Daslang/Runtime.cpp
        src/Engine/Expression/ExpressionFunctions.cpp
        src/Engine/Script/GeometryFunctions.cpp
        PROPERTIES COMPILE_OPTIONS "-fno-rtti"
    )
endif()

# The engine is a self contained library with no knowledge of the ui or the
# operator plugins. The ui executable and the plugins both link against it, so
# the whole process shares one engine and one set of its singletons. The engine
# loads the plugins at runtime rather than linking them.
add_library(enzoEngine SHARED ${ENGINE_SOURCES})
target_link_libraries(enzoEngine PUBLIC glm::glm Eigen3::Eigen TBB::tbb Boost::filesystem Boost::system manifold::manifold libDaScript yaml-cpp::yaml-cpp)
target_include_directories(enzoEngine PUBLIC ${ENGINE_INCLUDE_DIRECTORIES})
# Exports every engine symbol on Windows, otherwise MSVC exports nothing from a DLL
set_target_properties(enzoEngine PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
target_compile_definitions(enzoEngine PRIVATE
    ENZO_DEV_LIB_DIR="${ENZO_DEV_LIB_DIR}"
    ENZO_DEV_NODES_DIR="${ENZO_DEV_NODES_DIR}"
    ENZO_DEV_STATIC_DIR="${CMAKE_SOURCE_DIR}/static"
)



# Embeds each viewport shader as a string in a header named after the file,
# so Grid.hlsl becomes Graphics/Shaders/Grid.h holding shaders::gridSource.
set(GRAPHICS_SHADERS
    src/Graphics/Shaders/CameraPrim.hlsl
    src/Graphics/Shaders/LightPrim.hlsl
    src/Graphics/Shaders/Common.hlsli
    src/Graphics/Shaders/Grid.hlsl
    src/Graphics/Shaders/Mesh.hlsl
    src/Graphics/Shaders/Points.hlsl
)
set(GRAPHICS_GENERATED_DIR "${CMAKE_BINARY_DIR}/generated")
foreach(shaderPath ${GRAPHICS_SHADERS})
    get_filename_component(shaderFile ${shaderPath} NAME_WE)
    string(SUBSTRING ${shaderFile} 0 1 shaderFirstLetter)
    string(SUBSTRING ${shaderFile} 1 -1 shaderRest)
    string(TOLOWER ${shaderFirstLetter} shaderFirstLetter)
    set(shaderName "${shaderFirstLetter}${shaderRest}")
    file(READ ${shaderPath} shaderSource)
    # Reconfigures when the shader changes.
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${shaderPath})
    configure_file(cmake/ShaderSource.h.in "${GRAPHICS_GENERATED_DIR}/Graphics/Shaders/${shaderFile}.h" @ONLY)
endforeach()

# Renders the viewport without depending on Qt.
add_library(enzoGraphics STATIC
    src/Graphics/DisplayGeometry.cpp
    src/Graphics/GraphicsDevice.cpp
    src/Graphics/ViewportCamera.cpp
    src/Graphics/ViewportRenderer.cpp
    src/Graphics/Passes/CameraPrimPass.cpp
    src/Graphics/Passes/LightPrimPass.cpp
    src/Graphics/Passes/GridPass.cpp
    src/Graphics/Passes/MeshPass.cpp
    src/Graphics/Passes/NearestLights.cpp
    src/Graphics/Passes/PassSetup.cpp
    src/Graphics/Passes/PointPass.cpp
)
target_link_libraries(enzoGraphics PUBLIC enzoEngine PRIVATE Diligent-GraphicsEngineVk-static Diligent-Common DiligentFX Vulkan::Headers)
target_include_directories(enzoGraphics PUBLIC src PRIVATE ${GRAPHICS_GENERATED_DIR})


# QML application
qt_add_executable(${AppExec}
    src/Gui/main.cpp
    src/Gui/Style/ThemeLoader.cpp
    src/Gui/Style/ThemeStore.cpp
    src/Gui/Style/ThemeViewModel.cpp
    src/Gui/Settings/InterfaceViewModel.cpp
    src/Gui/Spreadsheet/AttributeTableModel.cpp
    src/Gui/Spreadsheet/PrimitiveTreeModel.cpp
    src/Gui/Spreadsheet/SpreadsheetViewModel.cpp
    src/Gui/Network/NodeListModel.cpp
    src/Gui/Network/NodeLinkListModel.cpp
    src/Gui/Network/NetworkViewModel.cpp
    src/Gui/Network/CookThrottle.cpp
    src/Gui/Parameters/ParameterItem.cpp
    src/Gui/Parameters/ParametersViewModel.cpp
    src/Gui/Timeline/TimelineViewModel.cpp
    src/Gui/Controllers/SceneController.cpp
    src/Gui/Components/IconFiles.cpp
    src/Gui/Components/IconImageProvider.cpp
    src/Gui/Viewport/ViewportViewModel.cpp
    src/Gui/Viewport/QtGraphicsBridge.cpp
    src/Gui/Viewport/ViewportNode.cpp
)

# Register Constants.qml and ParameterClipboard.qml as singletons
set_source_files_properties(src/Gui/Style/Constants.qml
    PROPERTIES QT_QML_SINGLETON_TYPE TRUE
)
set_source_files_properties(src/Gui/Components/ParameterClipboard.qml
    PROPERTIES QT_QML_SINGLETON_TYPE TRUE
)

qt_add_qml_module(${AppExec}
    URI Enzo
    VERSION 1.0
    # The prefix the qml engine searches by default, so an installed run finds
    # the module compiled into the binary.
    RESOURCE_PREFIX /qt/qml
    SOURCES
        src/Gui/Style/Theme.cpp
        src/Gui/Components/IconCursor.cpp
        src/Gui/Network/NodeLinkLayer.cpp
        src/Gui/Parameters/RampCurveItem.cpp
        src/Gui/Viewport/ViewportItem.cpp
    QML_FILES
        src/Gui/App.qml
        src/Gui/Utils.js
        src/Gui/Style/Constants.qml
        src/Gui/Components/Icon.qml
        src/Gui/Components/IconButton.qml
        src/Gui/Components/Panel.qml
        src/Gui/Components/ParameterLabel.qml
        src/Gui/Components/ScrollArea.qml
        src/Gui/Components/Slider.qml
        src/Gui/Components/PopupList.qml
        src/Gui/Components/Dropdown.qml
        src/Gui/Components/DropdownChevron.qml
        src/Gui/Components/ScaledWindow.qml
        src/Gui/Components/ExpressionEditor.qml
        src/Gui/Components/FocusReclaimer.qml
        src/Gui/Components/EditDismisser.qml
        src/Gui/Components/Stepper.qml
        src/Gui/Components/TextButton.qml
        src/Gui/Components/Tooltip.qml
        src/Gui/Components/NodePathLabel.qml
        src/Gui/Components/PlaceholderDialog.qml
        src/Gui/Components/ParameterClipboard.qml
        src/Gui/Components/ParameterContextMenu.qml
        src/Gui/Components/ParameterContextMenuAction.qml
        src/Gui/Components/ParameterContextMenuRow.qml
        src/Gui/Components/ParameterContextMenuTrigger.qml
        src/Gui/MenuBar/AppMenuBar.qml
        src/Gui/MenuBar/MenuBar.qml
        src/Gui/MenuBar/MenuPopup.qml
        src/Gui/Parameters/ParametersPanel.qml
        src/Gui/Parameters/ParameterRow.qml
        src/Gui/Parameters/ParameterList.qml
        src/Gui/Parameters/FloatSlider.qml
        src/Gui/Parameters/IntSlider.qml
        src/Gui/Parameters/Toggle.qml
        src/Gui/Parameters/ButtonStrip.qml
        src/Gui/Parameters/VectorParameter.qml
        src/Gui/Parameters/RangeDial.qml
        src/Gui/Parameters/StringParameter.qml
        src/Gui/Parameters/CodeParameter.qml
        src/Gui/Parameters/AttributeParameter.qml
        src/Gui/Parameters/DropdownParameter.qml
        src/Gui/Parameters/Group.qml
        src/Gui/Parameters/Divider.qml
        src/Gui/Parameters/RampEditor.qml
        src/Gui/Network/Network.qml
        src/Gui/Network/NetworkBackground.qml
        src/Gui/Network/NetworkEmptyHint.qml
        src/Gui/Network/NetworkNodes.qml
        src/Gui/Network/Node.qml
        src/Gui/Network/NetworkViewTransform.qml
        src/Gui/Network/NodeDropController.qml
        src/Gui/Network/LinkCutController.qml
        src/Gui/Network/LinkRedirectController.qml
        src/Gui/Network/NetworkMouse.qml
        src/Gui/Network/NetworkKeys.qml
        src/Gui/Network/NodeLinkController.qml
        src/Gui/Network/SelectionBox.qml
        src/Gui/Network/TabMenu.qml
        src/Gui/Spreadsheet/Spreadsheet.qml
        src/Gui/Spreadsheet/SpreadsheetHeader.qml
        src/Gui/Spreadsheet/AttributeTable.qml
        src/Gui/Spreadsheet/PrimitivesTree.qml
        src/Gui/Spreadsheet/ModeControl.qml
        src/Gui/Timeline/Timeline.qml
        src/Gui/Timeline/TimelineRuler.qml
        src/Gui/Settings/SettingsWindow.qml
        src/Gui/Settings/SettingsPlaceholder.qml
        src/Gui/Settings/ThemePage.qml
        src/Gui/Settings/ThemeSelector.qml
        src/Gui/Settings/ThemeSwatch.qml
        src/Gui/Settings/PaletteRow.qml
        src/Gui/Settings/NumberTrack.qml
        src/Gui/Settings/ColorPicker.qml
        src/Gui/Settings/ColorCompare.qml
        src/Gui/Settings/PendingChangesPrompt.qml
        src/Gui/Settings/KeymapPage.qml
        src/Gui/Settings/InterfacePage.qml
        src/Gui/Viewport/Viewport.qml
        src/Gui/Viewport/ViewportHud.qml
        src/Gui/Viewport/ViewportMouse.qml
    RESOURCES
        # Declares Constants.qml a singleton for the directory import.
        src/Gui/Style/qmldir
        # Declares ParameterClipboard.qml a singleton for the directory import.
        src/Gui/Components/qmldir
)

qt6_add_shaders(${AppExec} "enzoShaders"
    PREFIX
    "/"
    BASE
    "src/Gui/Shaders"
    FILES
    "src/Gui/Shaders/NetworkDots.frag"
)

# The themes the program ships with. They are compiled in so no missing or
# unreadable file can leave the application unstyled.
qt_add_resources(${AppExec} "enzoTheme"
    PREFIX
    "/"
    BASE
    "static"
    FILES
    "static/theme/default.yml"
    "static/theme/dark.yml"
    "static/theme/grey.yml"
    "static/theme/tokyo-night.yml"
    "static/theme/catppuccin-mocha.yml"
    "static/theme/violet.yml"
)

# A run from a build directory loads QML from here, so edits reload without a
# rebuild. An installed run loads the module compiled into the binary instead.
target_compile_definitions(${AppExec} PRIVATE
    ENZO_QML_SOURCE_DIR="${CMAKE_SOURCE_DIR}/src/Gui"
)

target_compile_definitions(${AppExec} PRIVATE ENZO_VERSION="${PROJECT_VERSION}")

set_target_properties(${AppExec} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${ENZO_DEV_STAGE_DIR}/bin"
)

target_link_libraries(${AppExec} PRIVATE enzoEngine enzoGraphics argparse::argparse Qt6::Quick Qt6::QuickControls2 Vulkan::Headers)
target_include_directories(${AppExec} PRIVATE
    ${ENGINE_INCLUDE_DIRECTORIES}
    # Folders holding QML_ELEMENT types, whose headers the generated type
    # registration includes by bare file name.
    src/Gui/Style
    src/Gui/Components
    src/Gui/Network
    src/Gui/Parameters
    src/Gui/Viewport
)


# Groups the install tree under enzo/ on Linux, so the bundled Qt stays out of
# the system lib folder. Windows installs straight into its own Enzo folder.
if(WIN32)
    set(ENZO_APP_DIR "")
else()
    set(ENZO_APP_DIR "${CMAKE_PROJECT_NAME}/")
endif()

# The layout every install rule writes into.
set(ENZO_BIN_DIR ${ENZO_APP_DIR}bin CACHE STRING "Binary install directory")
set(ENZO_LIB_DIR ${ENZO_APP_DIR}lib CACHE STRING "Library install directory")
set(ENZO_NODES_DIR ${ENZO_APP_DIR}nodes CACHE STRING "Node folder install directory")

# compile nodes
add_subdirectory(nodes)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/Packaging.cmake)




# tests
option(ENZO_BUILD_TESTS "Build tests and benchmarks" ON)
if(ENZO_BUILD_TESTS)
    Include(FetchContent)

    FetchContent_Declare(
      Catch2
      URL      ${ENZO_CATCH2_URL}
      URL_HASH SHA256=${ENZO_CATCH2_SHA256}
    )

    FetchContent_MakeAvailable(Catch2)

    add_executable(${TestExec}
        tests/main-tests.cpp
        tests/ExpressionContextTests.cpp
        tests/ExpressionEngineTests.cpp
        tests/PointScriptTests.cpp
        tests/MeshAttributeReaderTests.cpp
        tests/ScriptContextTests.cpp
        tests/GeometryFunctionsTests.cpp
        tests/ScriptNodeTests.cpp
        tests/ScriptEngineTests.cpp
        tests/CompiledProgramTests.cpp
        tests/ParameterTests.cpp
        tests/NetworkGraphTests.cpp
        tests/RampTests.cpp
        tests/SerializerTests.cpp
        tests/UndoTests.cpp
        tests/AttributeTests.cpp
        tests/NetworkTests.cpp
        tests/TimeTests.cpp
        tests/SelectionTests.cpp
        tests/MeshTests.cpp
        tests/BooleanUtilsTests.cpp
        tests/PrimitiveTests.cpp
        tests/PointLightTests.cpp
        tests/NodePacketTests.cpp
        tests/SharedCacheTests.cpp
        tests/AttributeTransferTests.cpp
        tests/PlaneCutTests.cpp
        tests/CellFractureNodeTests.cpp
        tests/PathTests.cpp
        tests/NetworkPathTests.cpp
        tests/NodeManifestTests.cpp
        tests/NodeTypeTests.cpp
        tests/NodeLoaderTests.cpp
        tests/GeometryImportTests.cpp
        tests/ModelRatNodeTests.cpp
        tests/TransformNodeTests.cpp
        tests/AttributeCreateNodeTests.cpp
        tests/CylinderNodeTests.cpp
        tests/SphereNodeTests.cpp
        tests/TorusNodeTests.cpp
        tests/LineNodeTests.cpp
        tests/SpiralNodeTests.cpp
        tests/DuplicateNodeTests.cpp
        tests/ReverseNodeTests.cpp
        tests/CopyToPointsNodeTests.cpp
        tests/TransformTests.cpp
        tests/ParameterItemTests.cpp
        tests/StyleTests.cpp
        tests/AttributeNoiseNodeTests.cpp
        tests/MountainNodeTests.cpp
        tests/GraphicsDeviceTests.cpp
        tests/ViewportCameraTests.cpp
        tests/DisplayGeometryTests.cpp
        tests/ViewportRendererTests.cpp
        tests/NearestLightsTests.cpp
        tests/AttributeTableModelTests.cpp
        tests/IconFilesTests.cpp
        src/Gui/Components/IconFiles.cpp
        src/Gui/Parameters/ParameterItem.cpp
        src/Gui/Spreadsheet/AttributeTableModel.cpp
    )
    set_target_properties(${TestExec} PROPERTIES AUTOMOC ON)
    target_link_libraries(${TestExec} PRIVATE enzoEngine enzoGraphics Qt6::Core Qt6::Gui Catch2::Catch2WithMain)
    target_include_directories(${TestExec} PRIVATE src)

    # Stage the test binary next to daslib so daslang resolves its standard
    # library the same way the app does.
    set_target_properties(${TestExec} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${ENZO_DEV_STAGE_DIR}/bin"
    )

    # benchmarks
    add_executable(${BenchExec}
        tests/Benchmarks.cpp
    )
    target_link_libraries(${BenchExec} PRIVATE enzoEngine Catch2::Catch2WithMain)

    # GUI unit tests, Qt and yaml-cpp only, no engine
    add_executable(enzoGuiTests
        tests/gui/ThemeLoaderTests.cpp
        src/Gui/Style/ThemeLoader.cpp
    )
    target_link_libraries(enzoGuiTests PRIVATE Qt6::Gui yaml-cpp::yaml-cpp Catch2::Catch2WithMain)
    target_include_directories(enzoGuiTests PRIVATE src)
    target_compile_definitions(enzoGuiTests PRIVATE
        ENZO_DEV_STATIC_DIR="${CMAKE_SOURCE_DIR}/static"
    )
endif()

