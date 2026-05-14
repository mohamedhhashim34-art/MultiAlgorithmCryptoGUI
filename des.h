#ifndef DES_H
#define DES_H

#include <QString>

class DES
{
public:
    static QString encrypt(QString text, QString key);
    static QString decrypt(QString text, QString key);
};

#endif
