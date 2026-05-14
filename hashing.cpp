#include "hashing.h"
#include <QCryptographicHash>

QString Hashing::md5(QString text)
{
    QByteArray hash = QCryptographicHash::hash(text.toUtf8(), QCryptographicHash::Md5);
    return hash.toHex();
}

QString Hashing::sha1(QString text)
{
    QByteArray hash = QCryptographicHash::hash(text.toUtf8(), QCryptographicHash::Sha1);
    return hash.toHex();
}

QString Hashing::sha256(QString text)
{
    QByteArray hash = QCryptographicHash::hash(text.toUtf8(), QCryptographicHash::Sha256);
    return hash.toHex();
}