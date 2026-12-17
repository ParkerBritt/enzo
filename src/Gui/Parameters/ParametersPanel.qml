import QtQuick
import QtQuick.Effects
import QtQuick.VectorImage
import Enzo
import "../Components"

// Floating panel showing the primary node's parameters.
Item {
    id: panel

    // Layout constants.
    readonly property real defaultWidth: 500
    readonly property real defaultHeight: 420
    readonly property real minWidth: 200
    readonly property real minHeight: 120
    // Space above and below the panel's content.
    readonly property real verticalMargin: 12
    // Inset between the panel edge and its content.
    readonly property real sideMargin: 16
    // Extra left padding inside each parameter row. Not all parameters will use this.
    readonly property real parameterInset: 20
    readonly property real maxHeightInset: 28
    readonly property real cornerGripSize: 18
    readonly property real edgeGripSize: 6
    readonly property real radius: Theme.var.panelRadius

    width: defaultWidth
    visible: parameters.hasNode

    // Follows the content height until a resize grip sets an explicit size.
    implicitHeight: Math.max(defaultHeight, header.height + verticalMargin * 2 + scroller.contentHeight)
    height: Math.min(implicitHeight, parent ? parent.height - maxHeightInset : implicitHeight)

    // Lifts the panel off the network behind it, so its edges stay readable
    // against a bright canvas.
    Rectangle {
        id: shadowCaster
        anchors.fill: parent
        radius: panel.radius
        color: Theme.parameter.panelColor
    }

    MultiEffect {
        source: shadowCaster
        anchors.fill: shadowCaster
        shadowEnabled: true
        shadowBlur: 1.0
        shadowOpacity: 0.55
        shadowVerticalOffset: 6
    }

    // The panel body, clipped to the rounded outline.
    Rectangle {
        id: body

        anchors.fill: parent
        clip: true
        radius: panel.radius
        color: Theme.parameter.panelColor

        // Gives the panel keyboard focus on hover, without blocking clicks to its
        // controls or stealing focus from a field being edited. Swallows the
        // wheel so it never reaches the network behind.
        MouseArea {
            id: panelHover

            anchors.fill: parent
            acceptedButtons: Qt.NoButton
            hoverEnabled: true
            onWheel: wheel => wheel.accepted = true
        }

        FocusReclaimer {
            target: panel
            area: panelHover
        }

        // Title strip naming the node the parameters belong to.
        Rectangle {
            id: header
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: headerRow.implicitHeight + panel.verticalMargin * 2
            topLeftRadius: panel.radius
            topRightRadius: panel.radius
            color: Theme.parameter.headerColor

            Row {
                id: headerRow
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: parent.left
                anchors.leftMargin: panel.sideMargin
                spacing: 10

                VectorImage {
                    width: 22
                    height: 22
                    anchors.verticalCenter: parent.verticalCenter
                    preferredRendererType: VectorImage.CurveRenderer
                    fillMode: VectorImage.PreserveAspectFit
                    source: parameters.nodeIconUrl
                }

                Column {
                    Text {
                        text: parameters.nodeType
                        color: Theme.var.textLabel
                        font.family: Theme.var.fontSans
                        font.pixelSize: 10
                    }
                    Text {
                        text: parameters.nodeName
                        color: Theme.var.textStrong
                        font.family: Theme.var.fontSans
                        font.pixelSize: 13
                        font.weight: Font.DemiBold
                    }
                }
            }
        }

        Rectangle {
            anchors.top: header.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            height: 1
            color: Theme.var.borderSoft
        }

        // Spans the full body width so the scrollbar sits in the side margin
        // rather than over a parameter row.
        ScrollArea {
            id: scroller

            anchors.top: header.bottom
            anchors.topMargin: panel.verticalMargin
            anchors.bottom: parent.bottom
            anchors.bottomMargin: panel.verticalMargin
            anchors.left: parent.left
            anchors.right: parent.right

            ParameterList {
                anchors.left: parent.left
                anchors.leftMargin: panel.sideMargin
                anchors.right: parent.right
                anchors.rightMargin: panel.sideMargin
                contentInset: panel.parameterInset
                model: parameters.parameters
            }
        }

        // Drawn last so the border isn't painted over by the header fill.
        Rectangle {
            anchors.fill: parent
            radius: panel.radius
            color: "transparent"
            border.color: Theme.var.borderSoft
        }
    }

    // Grip that resizes the panel from its left or bottom side, with the top
    // right corner held in place.
    component ResizeGrip: MouseArea {
        property bool resizesWidth
        property bool resizesHeight

        property point origin
        property real startWidth
        property real startHeight

        onPressed: mouse => {
            origin = mapToItem(null, mouse.x, mouse.y);
            startWidth = panel.width;
            startHeight = panel.height;
        }
        onPositionChanged: mouse => {
            if (!pressed)
                return;
            let here = mapToItem(null, mouse.x, mouse.y);
            if (resizesWidth)
                panel.width = Math.max(panel.minWidth, startWidth - (here.x - origin.x));
            if (resizesHeight)
                panel.height = Math.max(panel.minHeight, startHeight + (here.y - origin.y));
        }
    }

    ResizeGrip {
        width: panel.edgeGripSize
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        cursorShape: Qt.SizeHorCursor
        resizesWidth: true
    }

    ResizeGrip {
        height: panel.edgeGripSize
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        cursorShape: Qt.SizeVerCursor
        resizesHeight: true
    }

    // Sits above the edge grips where they overlap, so keep it declared last.
    ResizeGrip {
        width: panel.cornerGripSize
        height: panel.cornerGripSize
        anchors.left: parent.left
        anchors.bottom: parent.bottom
        cursorShape: Qt.SizeBDiagCursor
        resizesWidth: true
        resizesHeight: true
    }
}
