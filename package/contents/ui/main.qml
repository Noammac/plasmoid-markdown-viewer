import QtQuick 2.0
import QtQuick.Layouts 1.0
import org.kde.kirigami 2.20 as Kirigami
import org.kde.plasma.core 2.0 as PlasmaCore
import org.kde.plasma.plasmoid 2.0
import xyz.barnea.markdownviewer.private 1.0

PlasmoidItem {
    preferredRepresentation: fullRepresentation
    Layout.minimumWidth: Kirigami.Units.gridUnit * 24
    Layout.minimumHeight: textview.implicitHeight
    Layout.preferredWidth: textview.contentWidth
    Layout.preferredHeight: textview.contentHeight
    Layout.maximumWidth: 48 * Kirigami.Units.gridUnit
    Layout.maximumHeight: 63 * Kirigami.Units.gridUnit

    TextEdit {
        id: textview

        anchors.fill: parent
        leftPadding: Kirigami.Units.gridUnit
        rightPadding: Kirigami.Units.gridUnit

        readOnly: true
        color: PlasmaCore.Theme.textColor
        textFormat: TextEdit.MarkdownText
        wrapMode: TextEdit.Wrap
    }

    MarkdownRenderer {
        textDocument: textview.textDocument
        source: "/home/noammac/test.md"
    }
}
