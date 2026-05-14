#ifndef HASHING_H
#define HASHING_H

#include <QString>

class Hashing
{
public:
    static QString md5(QString text);
    static QString sha1(QString text);
    static QString sha256(QString text);
};

#endif