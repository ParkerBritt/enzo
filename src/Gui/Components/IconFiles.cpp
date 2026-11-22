#include "Gui/Components/IconFiles.h"
#include "Engine/Core/InstallPaths.h"
#include "Engine/Network/NodeTypeTable.h"

#include <QColor>
#include <QFile>
#include <QTemporaryDir>

namespace enzo::ui {

namespace {

const QString nodeIconPrefix = "node/";
const QString defaultNodeIconName = "nodeDefault";

// The greys node icons are drawn in, each standing in for a shade of the node's colour.
const QString iconFillColor = "#5a5a62";
const QString iconWireColor = "#a6a6ac";
const QString iconOutlineColor = "#f6f6f9";

// How far each shade sits from the node's colour toward white.
constexpr float wireWhiteMix = 0.75f;
constexpr float outlineWhiteMix = 0.75f;

/// @brief Returns the folder the recoloured node icons are written to, removed when the app closes.
const QTemporaryDir& getColoredIconDir()
{
    static const QTemporaryDir coloredIconDir;
    return coloredIconDir;
}

/// @brief Returns a node colour mixed toward the icon's white by a share from 0 to 1.
QColor mixTowardWhite(const QColor& nodeColor, float whiteShare)
{
    const QColor white(iconOutlineColor);
    const float nodeShare = 1.0f - whiteShare;
    return QColor::fromRgbF(
        nodeColor.redF() * nodeShare + white.redF() * whiteShare,
        nodeColor.greenF() * nodeShare + white.greenF() * whiteShare,
        nodeColor.blueF() * nodeShare + white.blueF() * whiteShare);
}

/// @brief Writes a copy of a node icon with its greys in shades of the node's colour.
///
/// @return The copy's path, or the original icon when the copy cannot be written.
std::filesystem::path writeColoredIcon(
    const std::filesystem::path& iconFile, const nt::NodeType& nodeType, const QColor& nodeColor)
{
    QFile source(QString::fromStdString(iconFile.string()));
    if (!source.open(QIODevice::ReadOnly)) return iconFile;

    QString svg = QString::fromUtf8(source.readAll());
    svg.replace(iconFillColor, nodeColor.name(), Qt::CaseInsensitive);
    svg.replace(iconWireColor, mixTowardWhite(nodeColor, wireWhiteMix).name(), Qt::CaseInsensitive);
    svg.replace(iconOutlineColor, mixTowardWhite(nodeColor, outlineWhiteMix).name(), Qt::CaseInsensitive);

    const QTemporaryDir& coloredIconDir = getColoredIconDir();
    if (!coloredIconDir.isValid()) return iconFile;

    const QString fileName =
        QString::fromStdString(nodeType.typeNamespace + "." + nodeType.internalName + ".svg");
    QFile copy(coloredIconDir.filePath(fileName));
    if (!copy.open(QIODevice::WriteOnly | QIODevice::Truncate)) return iconFile;
    copy.write(svg.toUtf8());
    return copy.fileName().toStdString();
}

} // namespace

std::filesystem::path getIconFile(const QString& name)
{
    // Node icons
    if (name.startsWith(nodeIconPrefix))
    {
        const std::string nodeTypeName = name.mid(nodeIconPrefix.size()).toStdString();
        const nt::NodeType* nodeType = nt::NodeTypeTable::getNodeType(nodeTypeName);
        if (!nodeType) return {};
        return getNodeIconFile(*nodeType);
    }

    // Lucide icons, then Enzo's own
    const std::filesystem::path iconsDir = getStaticDir() / "icons";
    const std::string fileName = name.toStdString() + ".svg";

    const std::filesystem::path lucidePath = iconsDir / "lucide" / fileName;
    if (std::filesystem::exists(lucidePath)) return lucidePath;

    const std::filesystem::path enzoPath = iconsDir / "enzo" / fileName;
    if (std::filesystem::exists(enzoPath)) return enzoPath;

    return {};
}

std::filesystem::path getNodeIconFile(const nt::NodeType& nodeType)
{
    const std::filesystem::path declaredIconFile = nodeType.getIconFile();
    const std::filesystem::path iconFile =
        declaredIconFile.empty() ? getIconFile(defaultNodeIconName) : declaredIconFile;

    const QColor nodeColor(QString::fromStdString(nodeType.color));
    if (!nodeColor.isValid()) return iconFile;
    return writeColoredIcon(iconFile, nodeType, nodeColor);
}

QUrl getNodeIconUrl(const nt::NodeType& nodeType)
{
    return QUrl::fromLocalFile(QString::fromStdString(getNodeIconFile(nodeType).string()));
}

} // namespace enzo::ui
