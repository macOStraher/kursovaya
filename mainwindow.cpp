#include "mainwindow.h"
#include <QApplication>
#include <QPlainTextEdit>
#include<QMenuBar> //создание "Файл" в приложении -> 2 лекция
#include <QMainWindow>
#include <QMenu>
#include <QAction>
#include <QFileDialog> //позволяет (расскрывать) название(?)(qmenubar)
#include <QString>
#include <QSyntaxHighlighter>
#include "syntaxhighlighter.h"
#include "textfile.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    QPlainTextEdit *editor = new QPlainTextEdit(this);
    setCentralWidget(editor);
    auto *highlighter = new SyntaxHighLighter(editor->document());
    QMenuBar *bar = menuBar();
    QMenu *fileMenu = bar->addMenu("Файл");
    QAction *openAction = fileMenu->addAction("Открыть");
    QAction *saveAsAction = fileMenu->addAction("Cохранить как");
    connect(openAction , &QAction::triggered,this, [this,editor]()
    {
        QString filePath = QFileDialog::getOpenFileName(this, "Файл (Открыть)") ;
        if(!filePath.isEmpty())
        {
            QString text;
            if (TextFile::readUtf8(filePath, text))
            {
                editor->setPlainText(text);
                setWindowTitle(filePath);
            }
        }

    });
    connect(saveAsAction, &QAction::triggered,this,[this,editor]()
    {
        QString fileName = QFileDialog::getSaveFileName (this, "Cохранить как");
        if(fileName.isEmpty())
        {
            return;
        }
        if (TextFile::writeUtf8(fileName, editor->toPlainText()))
        {
            setWindowTitle(fileName);
        }

    });
    QMenu *languageMenu = bar->addMenu("Язык");
    QAction *cppAction = languageMenu->addAction("C++");
    QAction *pythonAction = languageMenu->addAction("Python");

    connect(cppAction, &QAction::triggered, this, [highlighter]()
            {
                highlighter->setPythonMode(false);
            });

    connect(pythonAction, &QAction::triggered, this, [highlighter]()
            {
                highlighter->setPythonMode(true);
            });
}

MainWindow::~MainWindow() {}
