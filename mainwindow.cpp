#include "mainwindow.h"
#include "vigenere.h"
#include "vernam.h"
#include "playfair.h"
#include "rc4.h"
#include "hashing.h"
#include "rsa.h"
#include "aes.h"
#include "des.h"
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTextEdit>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QFrame>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    resize(900, 700);
    setWindowTitle("Multi-Algorithm Crypto Tool");

    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(35, 25, 35, 25);
    mainLayout->setSpacing(16);

    QLabel *title = new QLabel("Multi-Algorithm Crypto Tool");
    title->setAlignment(Qt::AlignCenter);
    title->setObjectName("titleLabel");

    QLabel *subtitle = new QLabel("Encrypt and Decrypt your data securely");
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setObjectName("subtitleLabel");

    QLabel *icon = new QLabel("🔒");
    icon->setAlignment(Qt::AlignCenter);
    icon->setObjectName("iconLabel");

    QFrame *plainCard = new QFrame();
    plainCard->setObjectName("card");

    QVBoxLayout *plainLayout = new QVBoxLayout(plainCard);
    plainLayout->setContentsMargins(12, 12, 12, 12);

    QLabel *plainLabel = new QLabel("Plain Text");
    plainTextEdit = new QTextEdit();
    plainTextEdit->setMinimumHeight(130);

    plainLayout->addWidget(plainLabel);
    plainLayout->addWidget(plainTextEdit);

    QFrame *keyCard = new QFrame();
    keyCard->setObjectName("card");

    QVBoxLayout *keyLayout = new QVBoxLayout(keyCard);
    keyLayout->setContentsMargins(12, 12, 12, 12);

    QLabel *keyLabel = new QLabel("Key");
    keyLineEdit = new QLineEdit();
    keyLineEdit->setPlaceholderText("Enter your secret key");

    keyLayout->addWidget(keyLabel);
    keyLayout->addWidget(keyLineEdit);

    QFrame *algoCard = new QFrame();
    algoCard->setObjectName("card");

    QVBoxLayout *algoLayout = new QVBoxLayout(algoCard);
    algoLayout->setContentsMargins(12, 12, 12, 12);

    QLabel *algoLabel = new QLabel("Algorithm");
    algorithmComboBox = new QComboBox();
    algorithmComboBox->addItems({
        "Select Algorithm",
        "Vigenere Cipher",
        "Vernam Cipher",
        "Playfair Cipher",
        "DES",
        "AES",
        "RC4",
        "RSA",
        "MD5",
        "SHA-1",
        "SHA-256"
    });

    algoLayout->addWidget(algoLabel);
    algoLayout->addWidget(algorithmComboBox);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(12);

    encryptButton = new QPushButton("🔒 Encrypt");
    decryptButton = new QPushButton("🔓 Decrypt");

    encryptButton->setObjectName("encryptButton");
    decryptButton->setObjectName("decryptButton");

    buttonLayout->addWidget(encryptButton);
    buttonLayout->addWidget(decryptButton);

    QFrame *cipherCard = new QFrame();
    cipherCard->setObjectName("card");

    QVBoxLayout *cipherLayout = new QVBoxLayout(cipherCard);
    cipherLayout->setContentsMargins(12, 12, 12, 12);

    QLabel *cipherLabel = new QLabel("Cipher Text");
    cipherTextEdit = new QTextEdit();
    cipherTextEdit->setMinimumHeight(130);

    cipherLayout->addWidget(cipherLabel);
    cipherLayout->addWidget(cipherTextEdit);

    mainLayout->addWidget(title);
    mainLayout->addWidget(subtitle);
    mainLayout->addWidget(icon);
    mainLayout->addWidget(plainCard);
    mainLayout->addWidget(keyCard);
    mainLayout->addWidget(algoCard);
    mainLayout->addLayout(buttonLayout);
    mainLayout->addWidget(cipherCard);

    setStyleSheet(R"(
        QMainWindow, QWidget {
            background-color: #111827;
            color: #E5E7EB;
            font-family: Segoe UI;
            font-size: 14px;
        }

        QLabel {
            color: #93C5FD;
            font-weight: bold;
        }

        QLabel#titleLabel {
            color: #F9FAFB;
            font-size: 28px;
            font-weight: normal;
        }

        QLabel#subtitleLabel {
            color: #9CA3AF;
            font-size: 14px;
            font-weight: normal;
        }

        QLabel#iconLabel {
            color: #3B82F6;
            font-size: 22px;
        }

        QFrame#card {
            background-color: #1F2937;
            border: 1px solid #374151;
            border-radius: 12px;
        }

        QTextEdit, QLineEdit, QComboBox {
            background-color: #111827;
            color: #FFFFFF;
            border: 1px solid #374151;
            border-radius: 8px;
            padding: 10px;
        }

        QTextEdit:focus, QLineEdit:focus, QComboBox:focus {
            border: 1px solid #3B82F6;
        }

        QPushButton {
            border-radius: 8px;
            padding: 14px;
            color: white;
            font-weight: bold;
            font-size: 14px;
        }

        QPushButton#encryptButton {
            background-color: #2563EB;
        }

        QPushButton#encryptButton:hover {
            background-color: #1D4ED8;
        }

        QPushButton#decryptButton {
            background-color: #16A34A;
        }

        QPushButton#decryptButton:hover {
            background-color: #15803D;
        }
    )");


    connect(encryptButton, &QPushButton::clicked, this, [=]() {
        QString plainText = plainTextEdit->toPlainText();
        QString key = keyLineEdit->text();
        QString algorithm = algorithmComboBox->currentText();

        if (algorithm == "Vigenere Cipher") {
            QString encrypted = Vigenere::encrypt(plainText, key);
            cipherTextEdit->setPlainText(encrypted);
        }
        else if (algorithm == "Vernam Cipher") {
            QString encrypted = Vernam::encrypt(plainText, key);
            cipherTextEdit->setPlainText(encrypted);
        }
        else if (algorithm == "Playfair Cipher") {
            QString encrypted = Playfair::encrypt(plainText, key);
            cipherTextEdit->setPlainText(encrypted);
        }
        else if (algorithm == "RC4") {
            QString encrypted = RC4::encrypt(plainText, key);
            cipherTextEdit->setPlainText(encrypted);
        }
        else if (algorithm == "MD5") {
            cipherTextEdit->setPlainText(Hashing::md5(plainText));
        }
        else if (algorithm == "SHA-1") {
            cipherTextEdit->setPlainText(Hashing::sha1(plainText));
        }
        else if (algorithm == "SHA-256") {
            cipherTextEdit->setPlainText(Hashing::sha256(plainText));
        }
        else if (algorithm == "RSA") {
            QString encrypted = RSA::encrypt(plainText, key);
            cipherTextEdit->setPlainText(encrypted);
        }
        else if (algorithm == "AES") {
            QString encrypted = AES::encrypt(plainText, key);
            cipherTextEdit->setPlainText(encrypted);
        }
        else if (algorithm == "DES") {
            QString encrypted = DES::encrypt(plainText, key);
            cipherTextEdit->setPlainText(encrypted);
        }
    });

    connect(decryptButton, &QPushButton::clicked, this, [=]() {
        QString cipherText = cipherTextEdit->toPlainText();
        QString key = keyLineEdit->text();
        QString algorithm = algorithmComboBox->currentText();

        if (algorithm == "Vigenere Cipher") {
            QString decrypted = Vigenere::decrypt(cipherText, key);
            plainTextEdit->setPlainText(decrypted);
        }
        else if (algorithm == "Vernam Cipher") {
            QString decrypted = Vernam::decrypt(cipherText, key);
            plainTextEdit->setPlainText(decrypted);
        }
        else if (algorithm == "Playfair Cipher") {
            QString decrypted = Playfair::decrypt(cipherText, key);
            plainTextEdit->setPlainText(decrypted);
        }
        else if (algorithm == "RC4") {
            QString decrypted = RC4::decrypt(cipherText, key);
            plainTextEdit->setPlainText(decrypted);
        }
        else if (algorithm == "RSA") {
            QString decrypted = RSA::decrypt(cipherText, key);
            plainTextEdit->setPlainText(decrypted);
        }
        else if (algorithm == "MD5" || algorithm == "SHA-1" || algorithm == "SHA-256") {
            plainTextEdit->setPlainText("Hashing is one-way and cannot be decrypted.");
        }
        else if (algorithm == "AES") {
            QString decrypted = AES::decrypt(cipherText, key);
            plainTextEdit->setPlainText(decrypted);
        }
        else if (algorithm == "DES") {
            QString decrypted = DES::decrypt(cipherText, key);
            plainTextEdit->setPlainText(decrypted);
        }
    });

    connect(algorithmComboBox, &QComboBox::currentTextChanged, this, [=](const QString &algorithm) {
        if (algorithm == "MD5" || algorithm == "SHA-1" || algorithm == "SHA-256") {
            keyLineEdit->clear();
            keyLineEdit->setEnabled(false);
            keyLineEdit->setPlaceholderText("No key required for hashing");
        } else {
            keyLineEdit->setEnabled(true);
            keyLineEdit->setPlaceholderText("Enter your secret key");
        }
    });
}

MainWindow::~MainWindow()
{
}