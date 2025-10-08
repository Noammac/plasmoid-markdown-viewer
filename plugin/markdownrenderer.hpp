#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QFileSystemWatcher>
#include <QString>
#include <QTimer>
#include <KDirWatch>
#include <QQuickTextDocument>

class MarkdownRenderer : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString source READ source WRITE setSource NOTIFY sourceChanged)
    Q_PROPERTY(QQuickTextDocument* textDocument READ textDocument WRITE setTextDocument)

public:
    explicit MarkdownRenderer(QObject* parent = nullptr);
    ~MarkdownRenderer() override;

    QString source() const;
    QQuickTextDocument* textDocument() const;

    void setSource(const QString& source);
    void setTextDocument(QQuickTextDocument* textDocument);

public Q_SLOTS:
    Q_SLOT void markdownFileChanged(const QString& path);

    /// Allows for setting a short timeout before attempting to reload the file. Prevent constant
    /// reloads in the case of frequent bite-sized writes. Idea stolen from Okular.
    Q_SLOT void reloadMarkdownFile();

Q_SIGNALS:
    void sourceChanged();

private:
    QString m_sourcePath;
    QTimer m_reloadTimer;
    KDirWatch m_watcher;
    QQuickTextDocument* m_textDocument;

    void renderFile(const QString& path);
    void showError(const QString& errorMessage);
};
