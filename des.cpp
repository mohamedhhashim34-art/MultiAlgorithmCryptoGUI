#include "des.h"

#include <windows.h>
#include <bcrypt.h>
#include <QByteArray>

#ifndef NT_SUCCESS
#define NT_SUCCESS(Status) (((NTSTATUS)(Status)) >= 0)
#endif

QString DES::encrypt(QString text, QString key)
{
    QByteArray keyBytes = key.toUtf8();

    if (keyBytes.size() != 8)
        return "Error: DES key must be exactly 8 characters.";

    QByteArray plainBytes = text.toUtf8();
    QByteArray iv(8, 0);

    BCRYPT_ALG_HANDLE hAlg = nullptr;
    BCRYPT_KEY_HANDLE hKey = nullptr;

    DWORD objectLength = 0;
    DWORD dataLength = 0;
    DWORD cipherLength = 0;

    NTSTATUS status = BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_DES_ALGORITHM, nullptr, 0);
    if (!NT_SUCCESS(status))
        return "Error: Cannot open DES provider.";

    status = BCryptSetProperty(
        hAlg,
        BCRYPT_CHAINING_MODE,
        reinterpret_cast<PUCHAR>(const_cast<wchar_t*>(BCRYPT_CHAIN_MODE_CBC)),
        sizeof(BCRYPT_CHAIN_MODE_CBC),
        0
        );

    if (!NT_SUCCESS(status)) {
        BCryptCloseAlgorithmProvider(hAlg, 0);
        return "Error: Cannot set DES mode.";
    }

    status = BCryptGetProperty(
        hAlg,
        BCRYPT_OBJECT_LENGTH,
        reinterpret_cast<PUCHAR>(&objectLength),
        sizeof(DWORD),
        &dataLength,
        0
        );

    if (!NT_SUCCESS(status)) {
        BCryptCloseAlgorithmProvider(hAlg, 0);
        return "Error: Cannot get DES object length.";
    }

    QByteArray keyObject(objectLength, 0);

    status = BCryptGenerateSymmetricKey(
        hAlg,
        &hKey,
        reinterpret_cast<PUCHAR>(keyObject.data()),
        objectLength,
        reinterpret_cast<PUCHAR>(keyBytes.data()),
        keyBytes.size(),
        0
        );

    if (!NT_SUCCESS(status)) {
        BCryptCloseAlgorithmProvider(hAlg, 0);
        return "Error: Cannot generate DES key.";
    }

    status = BCryptEncrypt(
        hKey,
        reinterpret_cast<PUCHAR>(plainBytes.data()),
        plainBytes.size(),
        nullptr,
        reinterpret_cast<PUCHAR>(iv.data()),
        iv.size(),
        nullptr,
        0,
        &cipherLength,
        BCRYPT_BLOCK_PADDING
        );

    if (!NT_SUCCESS(status)) {
        BCryptDestroyKey(hKey);
        BCryptCloseAlgorithmProvider(hAlg, 0);
        return "Error: DES encryption size calculation failed.";
    }

    QByteArray cipherBytes(cipherLength, 0);
    iv.fill(0);

    status = BCryptEncrypt(
        hKey,
        reinterpret_cast<PUCHAR>(plainBytes.data()),
        plainBytes.size(),
        nullptr,
        reinterpret_cast<PUCHAR>(iv.data()),
        iv.size(),
        reinterpret_cast<PUCHAR>(cipherBytes.data()),
        cipherBytes.size(),
        &cipherLength,
        BCRYPT_BLOCK_PADDING
        );

    BCryptDestroyKey(hKey);
    BCryptCloseAlgorithmProvider(hAlg, 0);

    if (!NT_SUCCESS(status))
        return "Error: DES encryption failed.";

    cipherBytes.resize(cipherLength);
    return cipherBytes.toHex(' ').toUpper();
}

QString DES::decrypt(QString text, QString key)
{
    QByteArray keyBytes = key.toUtf8();

    if (keyBytes.size() != 8)
        return "Error: DES key must be exactly 8 characters.";

    QByteArray cipherBytes = QByteArray::fromHex(text.toUtf8().replace(" ", ""));
    QByteArray iv(8, 0);

    BCRYPT_ALG_HANDLE hAlg = nullptr;
    BCRYPT_KEY_HANDLE hKey = nullptr;

    DWORD objectLength = 0;
    DWORD dataLength = 0;
    DWORD plainLength = 0;

    NTSTATUS status = BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_DES_ALGORITHM, nullptr, 0);
    if (!NT_SUCCESS(status))
        return "Error: Cannot open DES provider.";

    status = BCryptSetProperty(
        hAlg,
        BCRYPT_CHAINING_MODE,
        reinterpret_cast<PUCHAR>(const_cast<wchar_t*>(BCRYPT_CHAIN_MODE_CBC)),
        sizeof(BCRYPT_CHAIN_MODE_CBC),
        0
        );

    if (!NT_SUCCESS(status)) {
        BCryptCloseAlgorithmProvider(hAlg, 0);
        return "Error: Cannot set DES mode.";
    }

    status = BCryptGetProperty(
        hAlg,
        BCRYPT_OBJECT_LENGTH,
        reinterpret_cast<PUCHAR>(&objectLength),
        sizeof(DWORD),
        &dataLength,
        0
        );

    if (!NT_SUCCESS(status)) {
        BCryptCloseAlgorithmProvider(hAlg, 0);
        return "Error: Cannot get DES object length.";
    }

    QByteArray keyObject(objectLength, 0);

    status = BCryptGenerateSymmetricKey(
        hAlg,
        &hKey,
        reinterpret_cast<PUCHAR>(keyObject.data()),
        objectLength,
        reinterpret_cast<PUCHAR>(keyBytes.data()),
        keyBytes.size(),
        0
        );

    if (!NT_SUCCESS(status)) {
        BCryptCloseAlgorithmProvider(hAlg, 0);
        return "Error: Cannot generate DES key.";
    }

    status = BCryptDecrypt(
        hKey,
        reinterpret_cast<PUCHAR>(cipherBytes.data()),
        cipherBytes.size(),
        nullptr,
        reinterpret_cast<PUCHAR>(iv.data()),
        iv.size(),
        nullptr,
        0,
        &plainLength,
        BCRYPT_BLOCK_PADDING
        );

    if (!NT_SUCCESS(status)) {
        BCryptDestroyKey(hKey);
        BCryptCloseAlgorithmProvider(hAlg, 0);
        return "Error: DES decryption size calculation failed.";
    }

    QByteArray plainBytes(plainLength, 0);
    iv.fill(0);

    status = BCryptDecrypt(
        hKey,
        reinterpret_cast<PUCHAR>(cipherBytes.data()),
        cipherBytes.size(),
        nullptr,
        reinterpret_cast<PUCHAR>(iv.data()),
        iv.size(),
        reinterpret_cast<PUCHAR>(plainBytes.data()),
        plainBytes.size(),
        &plainLength,
        BCRYPT_BLOCK_PADDING
        );

    BCryptDestroyKey(hKey);
    BCryptCloseAlgorithmProvider(hAlg, 0);

    if (!NT_SUCCESS(status))
        return "Error: DES decryption failed.";

    plainBytes.resize(plainLength);
    return QString::fromUtf8(plainBytes);
}