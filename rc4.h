#ifndef RC4_H
#define RC4_H

#include <QString>
#include <QVector>

class RC4
{
public:
    static QString encrypt(QString text, QString key);
    static QString decrypt(QString text, QString key);

private:
    static QByteArray rc4Process(QByteArray data, QByteArray key);
};

#endif