#ifndef VERNAM_H
#define VERNAM_H

#include <QString>

class Vernam
{
public:
    static QString encrypt(QString text, QString key);
    static QString decrypt(QString text, QString key);
};

#endif