#include "rsa.h"
#include <QStringList>

long long RSA::gcd(long long a, long long b)
{
    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

long long RSA::modInverse(long long e, long long phi)
{
    for (long long d = 1; d < phi; d++) {
        if ((e * d) % phi == 1)
            return d;
    }
    return -1;
}

long long RSA::modPower(long long base, long long exp, long long mod)
{
    long long result = 1;
    base %= mod;

    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;

        exp = exp / 2;
        base = (base * base) % mod;
    }

    return result;
}

QString RSA::encrypt(QString text, QString key)
{
    QStringList parts = key.split(" ", Qt::SkipEmptyParts);

    if (parts.size() != 3)
        return "Error: Key format must be: p q e";

    long long p = parts[0].toLongLong();
    long long q = parts[1].toLongLong();
    long long e = parts[2].toLongLong();

    long long n = p * q;
    long long phi = (p - 1) * (q - 1);

    if (gcd(e, phi) != 1)
        return "Error: e must be coprime with phi.";

    QString result = "";

    for (QChar ch : text) {
        long long m = ch.unicode();
        long long c = modPower(m, e, n);
        result += QString::number(c) + " ";
    }

    return result.trimmed();
}

QString RSA::decrypt(QString text, QString key)
{
    QStringList parts = key.split(" ", Qt::SkipEmptyParts);

    if (parts.size() != 3)
        return "Error: Key format must be: p q e";

    long long p = parts[0].toLongLong();
    long long q = parts[1].toLongLong();
    long long e = parts[2].toLongLong();

    long long n = p * q;
    long long phi = (p - 1) * (q - 1);
    long long d = modInverse(e, phi);

    if (d == -1)
        return "Error: Could not calculate private key.";

    QStringList cipherBlocks = text.split(" ", Qt::SkipEmptyParts);
    QString result = "";

    for (qsizetype i = 0; i < cipherBlocks.size(); ++i) {
        long long c = cipherBlocks.at(i).toLongLong();
        long long m = modPower(c, d, n);
        result += QChar(static_cast<char32_t>(m));
    }

    return result;
}