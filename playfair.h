#ifndef PLAYFAIR_H
#define PLAYFAIR_H

#include <QString>
#include <QVector>

class Playfair
{
public:
    static QString encrypt(QString text, QString key);
    static QString decrypt(QString text, QString key);

private:
    static QVector<QVector<QChar>> generateMatrix(QString key);
    static QString prepareText(QString text);
    static void findPosition(const QVector<QVector<QChar>> &matrix, QChar ch, int &row, int &col);
};

#endif