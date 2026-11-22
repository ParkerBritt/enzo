#pragma once

#include "Engine/Network/NodeType.h"
#include <QString>
#include <QUrl>
#include <filesystem>

namespace enzo::ui {

/// @brief Returns the SVG file of an icon by name.
///
/// `getIconFile("plus")` gives the Lucide plus icon, and `getIconFile("node/enzo::grid")`
/// gives the grid node's icon.
///
/// @return The path, empty when no icon has the name.
std::filesystem::path getIconFile(const QString& name);

/// @brief Returns the SVG file of a node type's icon, or the default node icon when it ships none.
///
/// @note When the node type declares a colour the file is a copy with the icon's fill
/// grey `#5a5a62` in that colour and its wireframe grey `#a6a6ac` and outline white
/// `#f6f6f9` in a light tint of it.
std::filesystem::path getNodeIconFile(const nt::NodeType& nodeType);

/// @brief Returns the file url of a node type's icon.
QUrl getNodeIconUrl(const nt::NodeType& nodeType);

} // namespace enzo::ui
