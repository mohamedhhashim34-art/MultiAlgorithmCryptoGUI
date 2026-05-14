#include "vigenere.h"

QString Vigenere::encrypt(QString text, QString key)
{
    QString result = "";
    key = key.toUpper();

    if (key.isEmpty())
        return "Error: Key is required.";

    int keyIndex = 0;

    for (QChar ch : text) {
        if (ch.isLetter()) {
            bool isUpper = ch.isUpper();
            int textValue = ch.toUpper().unicode() - 'A';
            int keyValue = key[keyIndex % key.length()].unicode() - 'A';

            int encryptedValue = (textValue + keyValue) % 26;
            QChar encryptedChar = QChar(encryptedValue + 'A');

            result += isUpper ? encryptedChar : encryptedChar.toLower();
            keyIndex++;
        } else {
            result += ch;
        }
    }

    return result;
}

QString Vigenere::decrypt(QString text, QString key)
{
    QString result = "";
    key = key.toUpper();

    if (key.isEmpty())
        return "Error: Key is required.";

    int keyIndex = 0;

    for (QChar ch : text) {
        if (ch.isLetter()) {
            bool isUpper = ch.isUpper();
            int textValue = ch.toUpper().unicode() - 'A';
            int keyValue = key[keyIndex % key.length()].unicode() - 'A';

            int decryptedValue = (textValue - keyValue + 26) % 26;
            QChar decryptedChar = QChar(decryptedValue + 'A');

            result += isUpper ? decryptedChar : decryptedChar.toLower();
            keyIndex++;
        } else {
            result += ch;
        }
    }

    return result;
}