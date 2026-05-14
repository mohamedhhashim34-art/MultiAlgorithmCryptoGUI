#include "rc4.h"
#include <QByteArray>

QByteArray RC4::rc4Process(QByteArray data, QByteArray key)
{
    if (key.isEmpty())
        return QByteArray("Error: Key is required.");

    QVector<int> S(256);
    QVector<int> K(256);

    for (int i = 0; i < 256; i++) {
        S[i] = i;
        K[i] = key[i % key.size()];
    }

    int j = 0;

    for (int i = 0; i < 256; i++) {
        j = (j + S[i] + K[i]) % 256;
        std::swap(S[i], S[j]);
    }

    int i = 0;
    j = 0;

    QByteArray result;

    for (int n = 0; n < data.size(); n++) {
        i = (i + 1) % 256;
        j = (j + S[i]) % 256;

        std::swap(S[i], S[j]);

        int t = (S[i] + S[j]) % 256;
        int keyStreamByte = S[t];

        result.append(data[n] ^ keyStreamByte);
    }

    return result;
}

QString RC4::encrypt(QString text, QString key)
{
    if (key.isEmpty())
        return "Error: Key is required.";

    QByteArray encrypted = rc4Process(text.toUtf8(), key.toUtf8());
    return encrypted.toHex(' ').toUpper();
}

QString RC4::decrypt(QString text, QString key)
{
    if (key.isEmpty())
        return "Error: Key is required.";

    QByteArray cipherBytes = QByteArray::fromHex(text.toUtf8().replace(" ", ""));
    QByteArray decrypted = rc4Process(cipherBytes, key.toUtf8());

    return QString::fromUtf8(decrypted);
}