#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QFileSystemWatcher>
#include <KDirWatch>
#include <QString>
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

Q_SIGNALS:
    void sourceChanged();

private:
    QString m_sourcePath;
    KDirWatch m_watcher;
    QQuickTextDocument* m_textDocument;

    void renderFile(const QString& path);
};
