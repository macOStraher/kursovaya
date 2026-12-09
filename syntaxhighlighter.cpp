#include "syntaxhighlighter.h"

#include <QRegularExpression>

SyntaxHighLighter::SyntaxHighLighter(QTextDocument *document)
    : QSyntaxHighlighter(document)
{
}

void SyntaxHighLighter::setPythonMode(bool enabled)
{
    pythonMode = enabled;
    rehighlight();
}

void SyntaxHighLighter::highlightBlock(const QString &text)
{
    static const QRegularExpression pythonKeywords(QStringLiteral("\\b(def|if|else|return)\\b"));
    static const QRegularExpression cppKeywords(QStringLiteral("\\b(return|int|if|void|class)\\b"));
    static const QRegularExpression cppControlFlow(QStringLiteral("\\b(else|for|while)\\b"));

    const auto applyKeywords = [this, &text](const QRegularExpression &expression, Qt::GlobalColor color)
    {
        QTextCharFormat format;
        format.setFontWeight(QFont::Bold);
        format.setForeground(color);

        auto matches = expression.globalMatch(text);
        while (matches.hasNext())
        {
            const auto match = matches.next();
            setFormat(match.capturedStart(), match.capturedLength(), format);
        }
    };

    if (pythonMode)
    {
        applyKeywords(pythonKeywords, Qt::darkYellow);
    }
    else
    {
        applyKeywords(cppKeywords, Qt::darkMagenta);
        applyKeywords(cppControlFlow, Qt::red);
    }

    QTextCharFormat commentFormat;
    commentFormat.setFontWeight(QFont::Bold);
    commentFormat.setForeground(Qt::green);

    QTextCharFormat quotesFormat;
    quotesFormat.setFontWeight(QFont::Bold);
    quotesFormat.setForeground(Qt::blue);

    const QString commentMarker = pythonMode ? QStringLiteral("#") : QStringLiteral("//");
    decltype(text.size()) from = 0;
    while (from < text.size())
    {
        auto quoteStart = text.indexOf(QLatin1Char('"'), from);
        if (pythonMode)
        {
            const auto singleQuote = text.indexOf(QLatin1Char('\''), from);
            if (singleQuote != -1 && (quoteStart == -1 || singleQuote < quoteStart))
            {
                quoteStart = singleQuote;
            }
        }

        const auto commentStart = text.indexOf(commentMarker, from);
        if (commentStart != -1 && (quoteStart == -1 || commentStart < quoteStart))
        {
            setFormat(commentStart, text.size() - commentStart, commentFormat);
            break;
        }

        if (quoteStart == -1)
        {
            break;
        }

        const auto delimiter = text.at(quoteStart);
        auto quoteEnd = quoteStart + 1;
        while (quoteEnd < text.size() && text.at(quoteEnd) != delimiter)
        {
            // В Python обратный слеш вместе со следующим символом входит в строку.
            if (pythonMode && text.at(quoteEnd) == QLatin1Char('\\') && quoteEnd + 1 < text.size())
            {
                ++quoteEnd;
            }
            ++quoteEnd;
        }

        if (quoteEnd == text.size())
        {
            break;
        }

        setFormat(quoteStart, quoteEnd - quoteStart + 1, quotesFormat);
        from = quoteEnd + 1;
    }
}
