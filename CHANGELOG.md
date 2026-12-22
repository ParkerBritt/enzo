# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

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
[0.3.0]: https://github.com/ParkerBritt/enzo/compare/v0.2.0...v0.3.0
[0.2.0]: https://github.com/ParkerBritt/enzo/compare/v0.1.0...v0.2.0
[0.1.0]: https://github.com/ParkerBritt/enzo/releases/tag/v0.1.0
