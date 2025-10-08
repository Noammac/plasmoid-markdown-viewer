#include "markdownrenderer.hpp"
#include <QFileInfo>
#include <QFile>
#include <Kirigami/Platform/PlatformTheme>
#include <qqml.h>

using Kirigami::Platform::PlatformTheme;

MarkdownRenderer::MarkdownRenderer(QObject* parent) : QObject(parent), m_sourcePath(), m_reloadTimer(this),
    m_watcher(this), m_textDocument(nullptr) {
    m_reloadTimer.setSingleShot(true);

    connect(&m_reloadTimer, SIGNAL(timeout()),
            this, SLOT(reloadMarkdownFile()));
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
    m_sourcePath = source;

    // If the source and textDocument are set at the same time (e.g. from the QML), we'd like one
    // render call to be dispatched. In the source is set significantly after the textDocument
    // (e.g. source requires user choice), then this delay is barely noticable.
    m_reloadTimer.start(100);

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
        m_reloadTimer.start(250);
    }
}

void MarkdownRenderer::markdownFileChanged(const QString& path) {
    qDebug() << "Watched file changed! " << path;

    // As explained in Okular's source code (part/part.cpp), the timer will restart if this is
    // called while the timer's ongoing.
    m_reloadTimer.start(750);
}

void MarkdownRenderer::reloadMarkdownFile() {
    qDebug() << "File reload timer timed out";

    if (m_sourcePath.isEmpty()) {
        qDebug() << "No source path";
        return;
    }

    renderFile(m_sourcePath);
}

void MarkdownRenderer::renderFile(const QString& path) {
    qDebug() << "Rendering file: " << path;

    if (m_textDocument == nullptr) {
        qDebug() << "Attempted to render without text document...";
        return;
    }

    QFileInfo markdownFileInfo(path);
    if (!markdownFileInfo.exists() || !markdownFileInfo.isFile()) {
        qDebug() << "Markdown file does not exist or isn't a file";
        showError(QString::fromUtf8("File does not exist: ").append(path));
        return;
    }
    
    QFile markdownFile(path);
    if (!markdownFile.open(QIODeviceBase::OpenModeFlag::ReadOnly)) {
        showError(QString::fromUtf8("Failed to open specified file: ").append(path));
        return;
    }
    m_textDocument->textDocument()->setMarkdown(QString::fromUtf8(markdownFile.readAll()));
    markdownFile.close();
}

void MarkdownRenderer::showError(const QString& errorMessage) {
    if (m_textDocument == nullptr) {
        qDebug() << "Attempted to show error without text document...";
        return;
    }

    /// @see https://discuss.kde.org/t/how-to-get-correctly-kirigami-theme-colors/654
    static PlatformTheme* theme = reinterpret_cast<PlatformTheme*>(
        qmlAttachedPropertiesObject<PlatformTheme>(this, true)
    );

    const auto errorColor = theme->negativeTextColor().name();
    m_textDocument->textDocument()->setHtml(
        QString::fromUtf8("<h1 style=\"color: %1;\">Error: %2</h1>").arg(errorColor, errorMessage)
    );
}
