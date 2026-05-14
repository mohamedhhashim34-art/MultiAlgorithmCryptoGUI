#ifndef VIGENERE_H
#define VIGENERE_H

#include <QString>

class Vigenere
{
public:
    static QString encrypt(QString text, QString key);
    static QString decrypt(QString text, QString key);
};

#endif