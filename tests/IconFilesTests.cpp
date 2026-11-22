#include "Engine/Network/NodeLoader.h"
#include "Engine/Network/NodeTypeTable.h"
#include "Gui/Components/IconFiles.h"
#include <QFile>
#include <catch2/catch_test_macros.hpp>

using namespace enzo;

TEST_CASE("An icon name finds a Lucide icon")
{
    REQUIRE(ui::getIconFile("plus").filename() == "plus.svg");
}

TEST_CASE("A node icon name finds the node's own icon")
{
    nt::NodeLoader::loadNodes();
    const nt::NodeType& gridType = nt::NodeTypeTable::requireNodeType("enzo::grid");

    REQUIRE(ui::getIconFile("node/enzo::grid") == ui::getNodeIconFile(gridType));
}

TEST_CASE("An icon name nothing carries finds nothing")
{
    REQUIRE(ui::getIconFile("noSuchIcon").empty());
    REQUIRE(ui::getIconFile("node/enzo::noSuchNode").empty());
}

TEST_CASE("A node with no icon of its own finds the default node icon")
{
    nt::NodeLoader::loadNodes();
    nt::NodeType iconlessType = nt::NodeTypeTable::requireNodeType("enzo::grid");
    iconlessType.iconPath.clear();
    iconlessType.color.clear();

    REQUIRE(ui::getNodeIconFile(iconlessType).filename() == "nodeDefault.svg");
}

TEST_CASE("A node with no colour finds its own icon")
{
    nt::NodeLoader::loadNodes();
    nt::NodeType colorlessType = nt::NodeTypeTable::requireNodeType("enzo::torus");
    colorlessType.color.clear();

    REQUIRE(ui::getNodeIconFile(colorlessType) == colorlessType.getIconFile());
}

TEST_CASE("A node's colour replaces every grey in its icon")
{
    nt::NodeLoader::loadNodes();
    nt::NodeType coloredType = nt::NodeTypeTable::requireNodeType("enzo::torus");
    coloredType.color = "#ff0000";

    QFile coloredIcon(QString::fromStdString(ui::getNodeIconFile(coloredType).string()));
    REQUIRE(coloredIcon.open(QIODevice::ReadOnly));
    const QByteArray svg = coloredIcon.readAll();

    REQUIRE(svg.contains("#ff0000"));
    REQUIRE_FALSE(svg.contains("#5a5a62"));
    REQUIRE_FALSE(svg.contains("#a6a6ac"));
    REQUIRE_FALSE(svg.contains("#f6f6f9"));
}
