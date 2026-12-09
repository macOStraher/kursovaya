#include "textfile.h"

#include <QFile>
#include <QSaveFile>

bool TextFile::readUtf8(const QString &path, QString &text)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
    {
        return false;
    }

    const QByteArray bytes = file.readAll();
    if (file.error() != QFileDevice::NoError)
    {
        return false;
    }

    text = QString::fromUtf8(bytes);
    return true;
}

bool TextFile::writeUtf8(const QString &path, const QString &text)
{
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly))
    {
        return false;
    }

    const QByteArray bytes = text.toUtf8();
    if (file.write(bytes) != bytes.size())
    {
        return false;
    }

    return file.commit();
}
