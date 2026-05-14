#ifndef RSA_H
#define RSA_H

#include <QString>
#include <QVector>

class RSA
{
public:
    static QString encrypt(QString text, QString key);
    static QString decrypt(QString text, QString key);

private:
    static long long gcd(long long a, long long b);
    static long long modInverse(long long e, long long phi);
    static long long modPower(long long base, long long exp, long long mod);
};

#endif