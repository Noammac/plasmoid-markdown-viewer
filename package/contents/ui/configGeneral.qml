import QtCore 
import QtQuick 2.0
import QtQuick.Layouts 1.0
import QtQuick.Controls 2.5 as QQC2
import QtQuick.Dialogs as QQD
import org.kde.kirigami 2.20 as Kirigami
import org.kde.kcmutils as KCM


KCM.SimpleKCM {
    id: root

    property alias cfg_sourcePath: sourcePath.text

    Kirigami.FormLayout {

        RowLayout {
            Kirigami.FormData.label: "Markdown file:"

            QQC2.TextField {
                id: sourcePath
                placeholderText: "No file selected."
            }
            QQC2.Button {
                text: "Browse..."
                icon.name: "folder-symbolic"
                onClicked: fileDialogLoader.active = true

                Loader {
                    id: fileDialogLoader
                    active: false

                    sourceComponent: QQD.FileDialog {
                        id: fileDialog
                        currentFolder: StandardPaths.standardLocations(StandardPaths.HomeLocation)[0]
                        options: QQD.FileDialog.ReadOnly
                        nameFilters: [
                            "Markdown files (*.md)",
                            "Text files (*.txt)",
                            "All files (*)",
                        ]
                        onAccepted: {
                            // I'd rather convert the URL to a path here than deal with a QUrl
                            // on the renderer side...
                            var sourceUrl = new URL(fileDialog.selectedFile)
                            if (sourceUrl.protocol == "file:") {
                                sourcePath.text = sourceUrl.pathname
                            }
                            fileDialogLoader.active = false
                        }
                        onRejected: {
                            fileDialogLoader.active = false
                        }
                        Component.onCompleted: open()
                    }
                }
            }
        }
    }
}
