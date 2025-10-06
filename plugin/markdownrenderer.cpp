#include "markdownrenderer.hpp"
#include <QFileInfo>
#include <QFile>
#include <qlogging.h>

MarkdownRenderer::MarkdownRenderer(QObject* parent) : QObject(parent), m_watcher(this), m_textDocument(nullptr) {
    qDebug() << "MarkdownRenderer constructed";
    connect(&m_watcher, SIGNAL(fileChanged(const QString&)), this, SLOT(markdownFileChanged(const QString&)));
}

MarkdownRenderer::~MarkdownRenderer() {
    qDebug() << "MarkdownRenderer destroyed";
}

QString MarkdownRenderer::source() const {
    if (m_watcher.files().isEmpty()) {
        return {};
    }
    return m_watcher.files().constFirst();
}

void MarkdownRenderer::setSource(const QString& source) {
    const auto watchedFiles = m_watcher.files();
    if (watchedFiles.contains(source)) {
        return;
    }
    qDebug() << "Source changed";
    if (!watchedFiles.isEmpty()) {
        qDebug() << "Removing paths " << m_watcher.files();
        m_watcher.removePaths(m_watcher.files());
    }

    if (!m_watcher.addPath(source)) {
        qDebug() << "Failed to add path to watcher: " << source;
    }

    Q_EMIT sourceChanged();
    renderFile(source);
}

QQuickTextDocument* MarkdownRenderer::textDocument() const {
    return m_textDocument;
}

void MarkdownRenderer::setTextDocument(QQuickTextDocument* textDocument) {
    if (m_textDocument == textDocument) {
        return;
    }

    qDebug() << "TextDocument changed";
    m_textDocument = textDocument;
    m_textDocument->textDocument()->clear();

    const auto watchedFiles = m_watcher.files();
    if (!watchedFiles.isEmpty()) {
        renderFile(watchedFiles.constFirst());
    }
}

void MarkdownRenderer::markdownFileChanged(const QString& path) {
    qDebug() << "Watched file changed! " << path;

    if (!m_watcher.files().contains(path)) {
        qDebug() << "Watched file no longer watched. Could be due to rewrite.";
        if (!m_watcher.addPath(path)) {
            qDebug() << "Failed to rewatch file, it may no longer exist: " << path;
            return;
        }
    }

    renderFile(path);
}

void MarkdownRenderer::renderFile(const QString& path) {
    qDebug() << "Rendering file: " << path;

    if (m_textDocument == nullptr) {
        qDebug() << "No text document...";
        return;
    }

    QFileInfo markdownFileInfo(path);
    if (!markdownFileInfo.exists() || !markdownFileInfo.isFile()) {
        qDebug() << "Markdown file does not exist or isn't a file";
        m_textDocument->textDocument()->clear();
        return;
    }
    
    QFile markdownFile(path);
    markdownFile.open(QIODeviceBase::OpenModeFlag::ReadOnly);
    m_textDocument->textDocument()->setMarkdown(QString::fromUtf8(markdownFile.readAll()));
    markdownFile.close();
}
