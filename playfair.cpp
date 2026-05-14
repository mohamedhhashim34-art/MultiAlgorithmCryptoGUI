#include "playfair.h"

QVector<QVector<QChar>> Playfair::generateMatrix(QString key)
{
    key = key.toUpper().replace("J", "I");

    QString used = "";
    QString alphabet = "ABCDEFGHIKLMNOPQRSTUVWXYZ";

    for (QChar ch : key) {
        if (ch.isLetter() && !used.contains(ch)) {
            used += ch;
        }
    }

    for (QChar ch : alphabet) {
        if (!used.contains(ch)) {
            used += ch;
        }
    }

    QVector<QVector<QChar>> matrix(5, QVector<QChar>(5));
    int index = 0;

    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 5; col++) {
            matrix[row][col] = used[index++];
        }
    }

    return matrix;
}

QString Playfair::prepareText(QString text)
{
    text = text.toUpper().replace("J", "I");

    QString clean = "";
    for (QChar ch : text) {
        if (ch.isLetter()) {
            clean += ch;
        }
    }

    QString prepared = "";

    for (int i = 0; i < clean.length(); i++) {
        prepared += clean[i];

        if (i + 1 < clean.length() && clean[i] == clean[i + 1]) {
            prepared += 'X';
        }
    }

    if (prepared.length() % 2 != 0) {
        prepared += 'X';
    }

    return prepared;
}

void Playfair::findPosition(const QVector<QVector<QChar>> &matrix, QChar ch, int &row, int &col)
{
    if (ch == 'J') ch = 'I';

    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (matrix[r][c] == ch) {
                row = r;
                col = c;
                return;
            }
        }
    }
}

QString Playfair::encrypt(QString text, QString key)
{
    if (key.isEmpty())
        return "Error: Key is required.";

    QVector<QVector<QChar>> matrix = generateMatrix(key);
    QString prepared = prepareText(text);
    QString result = "";

    for (int i = 0; i < prepared.length(); i += 2) {
        QChar a = prepared[i];
        QChar b = prepared[i + 1];

        int row1 = 0, col1 = 0, row2 = 0, col2 = 0;
        findPosition(matrix, a, row1, col1);
        findPosition(matrix, b, row2, col2);

        if (row1 == row2) {
            result += matrix[row1][(col1 + 1) % 5];
            result += matrix[row2][(col2 + 1) % 5];
        } else if (col1 == col2) {
            result += matrix[(row1 + 1) % 5][col1];
            result += matrix[(row2 + 1) % 5][col2];
        } else {
            result += matrix[row1][col2];
            result += matrix[row2][col1];
        }
    }

    return result;
}

QString Playfair::decrypt(QString text, QString key)
{
    if (key.isEmpty())
        return "Error: Key is required.";

    QVector<QVector<QChar>> matrix = generateMatrix(key);

    QString clean = "";
    text = text.toUpper().replace("J", "I");

    for (QChar ch : text) {
        if (ch.isLetter()) {
            clean += ch;
        }
    }

    if (clean.length() % 2 != 0)
        return "Error: Cipher text length must be even.";

    QString result = "";

    for (int i = 0; i < clean.length(); i += 2) {
        QChar a = clean[i];
        QChar b = clean[i + 1];

        int row1 = 0, col1 = 0, row2 = 0, col2 = 0;
        findPosition(matrix, a, row1, col1);
        findPosition(matrix, b, row2, col2);

        if (row1 == row2) {
            result += matrix[row1][(col1 + 4) % 5];
            result += matrix[row2][(col2 + 4) % 5];
        } else if (col1 == col2) {
            result += matrix[(row1 + 4) % 5][col1];
            result += matrix[(row2 + 4) % 5][col2];
        } else {
            result += matrix[row1][col2];
            result += matrix[row2][col1];
        }
    }

    return result;
}