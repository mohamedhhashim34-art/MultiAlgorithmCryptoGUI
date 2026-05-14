#include "vernam.h"
#include <QStringList>

QString Vernam::encrypt(QString text, QString key)
{
    if (key.isEmpty())
        return "Error: Key is required.";

    if (key.length() != text.length())
        return "Error: In Vernam Cipher, key length must be equal to plain text length.";

    QString result = "";

    for (int i = 0; i < text.length(); i++) {
        QChar textChar = text[i];
        QChar keyChar = key[i];

        ushort encryptedValue = textChar.unicode() ^ keyChar.unicode();
        result += QString("%1 ").arg(encryptedValue, 2, 16, QChar('0')).toUpper();
    }

    return result.trimmed();
}

QString Vernam::decrypt(QString text, QString key)
{
    if (key.isEmpty())
        return "Error: Key is required.";

    QStringList hexValues = text.split(" ", Qt::SkipEmptyParts);

    if (hexValues.length() != key.length())
        return "Error: Key length must match cipher text blocks.";

    QString result = "";

    for (int i = 0; i < hexValues.length(); i++) {
        bool ok;
        ushort cipherValue = hexValues[i].toUShort(&ok, 16);

        if (!ok)
            return "Error: Invalid cipher text format.";

        QChar keyChar = key[i];
        ushort decryptedValue = cipherValue ^ keyChar.unicode();
        result += QChar(decryptedValue);
    }

    return result;
}