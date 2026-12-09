#ifndef SYNTAXHIGHLIGHTER_H
#define SYNTAXHIGHLIGHTER_H
#include <QSyntaxHighlighter>


class SyntaxHighLighter : public QSyntaxHighlighter
{
public:
    SyntaxHighLighter(QTextDocument *document);
    void setPythonMode(bool enabled);
protected:
    void highlightBlock(const QString &text);
private:
    bool pythonMode = true;
};

#endif
