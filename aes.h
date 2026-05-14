#ifndef AES_H
#define AES_H

#include <QString>

class AES
{
public:
    static QString encrypt(QString text, QString key);
    static QString decrypt(QString text, QString key);
};

#endif
