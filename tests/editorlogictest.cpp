#include "syntaxhighlighter.h"
#include "textfile.h"

#include <QColor>
#include <QFile>
#include <QTemporaryDir>
#include <QTextBlock>
#include <QTextDocument>
#include <QTextLayout>
#include <QtTest>

namespace
{
    QColor colorAt(const QTextDocument &document, int position)
    {
        const QTextBlock block = document.findBlock(position);
        const int offset = position - block.position();
        for (const auto &range : block.layout()->formats())
        {
            if (offset >= range.start && offset < range.start + range.length)
            {
                return range.format.foreground().color();
            }
        }
        return QColor();
    }
}

class EditorLogicTest : public QObject
{
    Q_OBJECT

private slots:
    void highlighting_data();
    void highlighting();
    void switchLanguage();
    void readAndWriteUtf8();
    void emptyFile();
    void fileErrors();
};

void EditorLogicTest::highlighting_data()
{
    QTest::addColumn<QString>("text");
    QTest::addColumn<bool>("pythonMode");
    QTest::addColumn<QString>("fragment");
    QTest::addColumn<QColor>("expected");

    QTest::newRow("python keyword") << QStringLiteral("def check():") << true
                                  << QStringLiteral("def") << QColor(Qt::darkYellow);
    QTest::newRow("python keyword boundary") << QStringLiteral("default = 1") << true
                                           << QStringLiteral("default") << QColor();
    QTest::newRow("python comment") << QStringLiteral("    # return True") << true
                                  << QStringLiteral("# return True") << QColor(Qt::green);
    QTest::newRow("python comment after code") << QStringLiteral("print(value) # return") << true
                                             << QStringLiteral("# return") << QColor(Qt::green);
    QTest::newRow("python hash in double quotes") << QStringLiteral("print(\"# if\") # tail") << true
                                                << QStringLiteral("\"# if\"") << QColor(Qt::blue);
    QTest::newRow("python hash in single quotes") << QStringLiteral("print('# if') # tail") << true
                                                << QStringLiteral("'# if'") << QColor(Qt::blue);
    QTest::newRow("python comment after strings") << QStringLiteral("\"text\" '# if' # tail") << true
                                                 << QStringLiteral("# tail") << QColor(Qt::green);
    QTest::newRow("python escaped quote") << QStringLiteral("x = 'it\\'s # text' # tail") << true
                                         << QStringLiteral("'it\\'s # text'") << QColor(Qt::blue);
    QTest::newRow("python escaped backslash") << QStringLiteral("x = '\\\\' # tail") << true
                                             << QStringLiteral("# tail") << QColor(Qt::green);
    QTest::newRow("python floor division") << QStringLiteral("n = 8 // 2") << true
                                          << QStringLiteral("// 2") << QColor();
    QTest::newRow("unclosed quote") << QStringLiteral("x = \"text") << true
                                   << QStringLiteral("\"text") << QColor();
    QTest::newRow("cpp type") << QStringLiteral("int number = 1;") << false
                             << QStringLiteral("int") << QColor(Qt::darkMagenta);
    QTest::newRow("cpp control flow") << QStringLiteral("while (ready)") << false
                                     << QStringLiteral("while") << QColor(Qt::red);
    QTest::newRow("cpp comment after code") << QStringLiteral("int x = 1; // while") << false
                                           << QStringLiteral("// while") << QColor(Qt::green);
    QTest::newRow("cpp slash in string") << QStringLiteral("auto url = \"https://example.com\";") << false
                                        << QStringLiteral("\"https://example.com\"") << QColor(Qt::blue);
    QTest::newRow("cpp comment after string") << QStringLiteral("\"https://example.com\"; // return") << false
                                             << QStringLiteral("// return") << QColor(Qt::green);
    QTest::newRow("cpp hash directive") << QStringLiteral("#include <QString>") << false
                                       << QStringLiteral("#include") << QColor();
}

void EditorLogicTest::highlighting()
{
    QFETCH(QString, text);
    QFETCH(bool, pythonMode);
    QFETCH(QString, fragment);
    QFETCH(QColor, expected);

    QTextDocument document(text);
    SyntaxHighLighter highlighter(&document);
    highlighter.setPythonMode(pythonMode);

    const int start = text.indexOf(fragment);
    QVERIFY(start >= 0);
    for (int position = start; position < start + fragment.size(); ++position)
    {
        QCOMPARE(colorAt(document, position), expected);
    }
    QCOMPARE(document.toPlainText(), text);
}

void EditorLogicTest::switchLanguage()
{
    QTextDocument document(QStringLiteral("def check():\nint x = 1;"));
    SyntaxHighLighter highlighter(&document);
    const int cppPosition = document.findBlockByNumber(1).position();

    highlighter.setPythonMode(true);
    QCOMPARE(colorAt(document, 0), QColor(Qt::darkYellow));
    QCOMPARE(colorAt(document, cppPosition), QColor());

    highlighter.setPythonMode(false);
    QCOMPARE(colorAt(document, 0), QColor());
    QCOMPARE(colorAt(document, cppPosition), QColor(Qt::darkMagenta));

    highlighter.setPythonMode(true);
    QCOMPARE(colorAt(document, 0), QColor(Qt::darkYellow));
    QCOMPARE(colorAt(document, cppPosition), QColor());
}

void EditorLogicTest::readAndWriteUtf8()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const QString path = directory.filePath(QStringLiteral("пример.cpp"));
    const QString original = QStringLiteral("// Привет, мир\nint x = 1;\n");
    QVERIFY(TextFile::writeUtf8(path, original));

    QFile file(path);
    QVERIFY(file.open(QIODevice::ReadOnly));
    QCOMPARE(file.readAll(), original.toUtf8());
    file.close();

    QString actual;
    QVERIFY(TextFile::readUtf8(path, actual));
    QCOMPARE(actual, original);

    const QString replacement = QStringLiteral("return 0;\n");
    QVERIFY(TextFile::writeUtf8(path, replacement));
    QVERIFY(TextFile::readUtf8(path, actual));
    QCOMPARE(actual, replacement);
}

void EditorLogicTest::emptyFile()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const QString path = directory.filePath(QStringLiteral("empty.txt"));
    QVERIFY(TextFile::writeUtf8(path, QString()));

    QString actual = QStringLiteral("старый текст");
    QVERIFY(TextFile::readUtf8(path, actual));
    QVERIFY(actual.isEmpty());
}

void EditorLogicTest::fileErrors()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());
    const QString path = directory.filePath(QStringLiteral("missing/file.txt"));
    QString result = QStringLiteral("старый текст");
    QVERIFY(!TextFile::readUtf8(path, result));
    QCOMPARE(result, QStringLiteral("старый текст"));
    QVERIFY(!TextFile::writeUtf8(path, result));
}

QTEST_MAIN(EditorLogicTest)
#include "editorlogictest.moc"
