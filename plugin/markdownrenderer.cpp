#include "markdownrenderer.hpp"
#include <QFileInfo>
#include <QFile>

MarkdownRenderer::MarkdownRenderer(QObject* parent) : QObject(parent), m_sourcePath(), m_watcher(this), m_textDocument(nullptr) {
    connect(&m_watcher, SIGNAL(created(const QString&)),
            this, SLOT(markdownFileChanged(const QString&)));
    connect(&m_watcher, SIGNAL(dirty(const QString&)),
            this, SLOT(markdownFileChanged(const QString&)));
}

MarkdownRenderer::~MarkdownRenderer() {
    qDebug() << "MarkdownRenderer destroyed";
}

QString MarkdownRenderer::source() const {
    return m_sourcePath;
}

void MarkdownRenderer::setSource(const QString& source) {
    if (source == m_sourcePath || m_watcher.contains(source)) {
        return;
    }

    m_watcher.removeFile(m_sourcePath);
    m_watcher.addFile(source);
    renderFile(source);

    m_sourcePath = source;

    qDebug() << "Source path changed: " << source;

    Q_EMIT sourceChanged();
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

    if (!m_sourcePath.isEmpty()) {
        renderFile(m_sourcePath);
    }
}

void MarkdownRenderer::markdownFileChanged(const QString& path) {
    qDebug() << "Watched file changed! " << path;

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
