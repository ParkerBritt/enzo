# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Light and Reverse nodes.
- Lighting in the viewport from light primitives.
- Viewport overlay with wireframe and point toggles and a camera dropdown.
- Pivot and transform order parameters on the Transform node.
- Owner parameter on the Attribute Noise node, for adding noise to vertex, face and primitive attributes.
- Worley noise type on the Attribute Noise node.
- Button strip parameter style, and icons on dropdown options.
- Automatic interface scaling, with settings for the scale and animation speed.
- Violet theme, which keeps the previous default colors.

### Changed

- The viewport now renders with Vulkan instead of OpenGL.
- Renamed the Path node to Primitive Rename.
- Renamed the Attach To parameter on the Attribute Create node to Owner.
- The parameter panel can now be resized from its edges as well as its corner.
- Dragging a slider no longer cooks the network more often than it can be displayed.
- Node geometry is now copy on write, improving performance and memory usage.
- New colors for the default theme.

### Removed

- Super Simplex noise type and Cellular Mode parameter on the Attribute Noise node.

### Fixed

- Crash when viewing the vertices or faces of a primitive that has none, such as a camera.
- Merging geometry no longer closes open faces.

## [0.6.0] - 2026-10-05

### Added

- Line, Spiral and Torus nodes.
- Icons for every node, shown in the network and the parameter panel header.
- Node types shown on nodes in the network.
- Script functions for reading point, vertex, face and primitive attributes, and for checking that an attribute exists.
- `curPt()`, `rand()` and `randVector()` script functions.
- Dark and Grey themes.

### Changed

- Clicking anywhere outside a parameter now finishes editing it.
- Updated the Catppuccin Mocha and Tokyo Night themes.

### Fixed

- Hover highlights in the network now update without moving the mouse.
- Corner rounding on the code parameter.

## [0.5.0] - 2026-09-25

### Added

- Attribute Noise, Mountain, Position Noise and Model: Rat nodes.
- Early version of a Script node, which runs a daslang script on every point and uses `@name` to read and write attributes.
- Node aliases, which define a new node as a preset of an existing one.
- Timeline, saved with the scene.
- Expressions can read the current time, and recook the node when it changes.
- Settings window with a theme page and palette editor.
- Catppuccin Mocha and Tokyo Night themes.
- Amplitude and attribute parameters on the Sine Wave node.

### Changed

- Links are now cut by holding C instead of dragging with Ctrl.
- Links now route around nodes with right angle bends.
- Renamed the `P` attribute to `Position`.
- The Copy To Points node is now much faster.

## [0.4.2] - 2026-09-14

### Added

- Cell Fracture node.
- Windows `.exe` installer.

### Changed

- Renamed the `enzoGui` executable to `enzo`.

## [0.4.1] - 2026-09-13

### Fixed

- Missing default theme when launching on Windows.

## [0.4.0] - 2026-09-13

### Added

- Attribute Create, Cylinder, Duplicate, Normal and Sphere nodes.
- Scale parameters on the Transform node.
- Node inputs that accept any number of connections.
- Dragging to select multiple nodes.
- Dropping a node onto a link to insert it, and Shift dragging a node to disconnect it.
- Shift+Enter to create a node connected to the selected one, and R to set the display flag.
- Dial, divider and attribute picker parameter styles.
- Wireframe toggle and smoothed normals in the viewport.
- Opening a scene from the command line.
- Windows builds, and AppImage and DEB packages for Linux.

### Changed

- Nodes are now defined by a YAML manifest and grouped into namespaces.
- The Merge node now takes any number of inputs.
- The Copy To Points node now orients copies from point normals.
- The parameter panel now scrolls when its contents do not fit.
- Raised the contrast of the network, parameter panel and spreadsheet.
- Changed the license from GPL v3 to MIT.

### Removed

- Ocean Surface node.

## [0.3.0] - 2026-08-14

Rewritting, and redesigning, the entire GUI in QML, replacing the Qt Widgets interface.

### Added

- YAML themes, with colors and node sizes that can be overridden per component from a user `theme.yml`.
- Expression editor for writing longer parameter expressions.
- Right click menu on parameters to copy, paste, reference and revert values and expressions.
- Dragging a link by its end to disconnect or redirect it.
- Drop shadows and a dot background in the network view.

### Changed

- Rebuilt the network view, parameter panel, spreadsheet, viewport panel and menu bar in QML.
- Links now snap to the closest port.

### Removed

- Wireframe toggle and camera dropdown in the viewport.

## [0.2.0] - 2026-08-14

### Added

- Scenes with multiple primitives, including cameras.
- Expressions on float, int, string and XYZ parameters, written in daslang. `prm()` reads another parameter and recooks the node when it changes.
- Undo and redo for node, connection, selection, display flag and parameter edits.
- Saving and opening scenes, with a recent files menu.
- Boolean, Camera, Circle, Copy To Points, Cube, Delete, Extrude, Path and Sweep nodes.
- Selections by group, range and wildcard, with inversion.
- Dropdown and ramp parameters.
- Parameter groups and tooltips, and parameters that hide or disable themselves.
- Error coloring on parameters whose expression fails.
- Wireframe toggle and camera dropdown in the viewport.
- Primitive tree and groups in the spreadsheet.
- GPL v3 license.

### Changed

- Geometry is now called a primitive.
- The Merge node now works with multiple primitives.
- Restyled the interface, with a new node menu and animations in the network view.

### Fixed

- Concave polygons now display correctly in the viewport.

## [0.1.0] - 2026-03-28

Initial release.

### Added

- Node network.
- Points and faces capable of carrying custom attributes.
- Plugin system for adding new node definitions.
- Geometry Import (OBJ), Grid, Merge, Ocean Surface, Sine Wave and Transform nodes.
- Network view with panning, zooming and connections.
- Searchable tab menu for placing nodes.
- Parameter panel with float, int, bool, string and XYZ parameters.
- Spreadsheet for viewing attributes.
- OpenGL viewport with points, lines, faces and a reference grid.
- RPM, Flatpak and tar.gz packages.

[Unreleased]: https://github.com/ParkerBritt/enzo/compare/v0.6.0...HEAD
[0.6.0]: https://github.com/ParkerBritt/enzo/compare/v0.5.0...v0.6.0
[0.5.0]: https://github.com/ParkerBritt/enzo/compare/v0.4.2...v0.5.0
[0.4.2]: https://github.com/ParkerBritt/enzo/compare/v0.4.1...v0.4.2
[0.4.1]: https://github.com/ParkerBritt/enzo/compare/v0.4.0...v0.4.1
[0.4.0]: https://github.com/ParkerBritt/enzo/compare/v0.3.0...v0.4.0
[0.3.0]: https://github.com/ParkerBritt/enzo/compare/v0.2.0...v0.3.0
[0.2.0]: https://github.com/ParkerBritt/enzo/compare/v0.1.0...v0.2.0
[0.1.0]: https://github.com/ParkerBritt/enzo/releases/tag/v0.1.0
