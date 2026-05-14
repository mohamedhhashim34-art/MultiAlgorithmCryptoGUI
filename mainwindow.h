#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

class QTextEdit;
class QLineEdit;
class QComboBox;
class QPushButton;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private:
    QTextEdit *plainTextEdit;
    QLineEdit *keyLineEdit;
    QComboBox *algorithmComboBox;
    QPushButton *encryptButton;
    QPushButton *decryptButton;
    QTextEdit *cipherTextEdit;

};

#endif