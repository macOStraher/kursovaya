#ifndef TEXTFILE_H
#define TEXTFILE_H

#include <QString>

namespace TextFile
{
    bool readUtf8(const QString &path, QString &text);
    bool writeUtf8(const QString &path, const QString &text);
}

#endif // TEXTFILE_H
