#include "aes.h"

#include <windows.h>
#include <bcrypt.h>
#include <QByteArray>

#ifndef NT_SUCCESS
#define NT_SUCCESS(Status) (((NTSTATUS)(Status)) >= 0)
#endif

QString AES::encrypt(QString text, QString key)
{
    QByteArray keyBytes = key.toUtf8();

    if (keyBytes.size() != 16)
        return "Error: AES key must be exactly 16 characters for 128-bit key.";

    QByteArray plainBytes = text.toUtf8();
    QByteArray iv(16, 0);

    BCRYPT_ALG_HANDLE hAlg = nullptr;
    BCRYPT_KEY_HANDLE hKey = nullptr;

    DWORD objectLength = 0;
    DWORD dataLength = 0;
    DWORD cipherLength = 0;

    NTSTATUS status;

    status = BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_AES_ALGORITHM, nullptr, 0);
    if (!NT_SUCCESS(status))
        return "Error: Cannot open AES provider.";

    status = BCryptSetProperty(
        hAlg,
        BCRYPT_CHAINING_MODE,
        reinterpret_cast<PUCHAR>(const_cast<wchar_t*>(BCRYPT_CHAIN_MODE_CBC)),
        sizeof(BCRYPT_CHAIN_MODE_CBC),
        0
        );

    if (!NT_SUCCESS(status)) {
        BCryptCloseAlgorithmProvider(hAlg, 0);
        return "Error: Cannot set AES mode.";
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
        return "Error: Cannot get AES object length.";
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
        return "Error: Cannot generate AES key.";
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
        return "Error: AES encryption size calculation failed.";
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
        return "Error: AES encryption failed.";

    cipherBytes.resize(cipherLength);
    return cipherBytes.toHex(' ').toUpper();
}

QString AES::decrypt(QString text, QString key)
{
    QByteArray keyBytes = key.toUtf8();

    if (keyBytes.size() != 16)
        return "Error: AES key must be exactly 16 characters for 128-bit key.";

    QByteArray cipherBytes = QByteArray::fromHex(text.toUtf8().replace(" ", ""));
    QByteArray iv(16, 0);

    BCRYPT_ALG_HANDLE hAlg = nullptr;
    BCRYPT_KEY_HANDLE hKey = nullptr;

    DWORD objectLength = 0;
    DWORD dataLength = 0;
    DWORD plainLength = 0;

    NTSTATUS status;

    status = BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_AES_ALGORITHM, nullptr, 0);
    if (!NT_SUCCESS(status))
        return "Error: Cannot open AES provider.";

    status = BCryptSetProperty(
        hAlg,
        BCRYPT_CHAINING_MODE,
        reinterpret_cast<PUCHAR>(const_cast<wchar_t*>(BCRYPT_CHAIN_MODE_CBC)),
        sizeof(BCRYPT_CHAIN_MODE_CBC),
        0
        );

    if (!NT_SUCCESS(status)) {
        BCryptCloseAlgorithmProvider(hAlg, 0);
        return "Error: Cannot set AES mode.";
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
        return "Error: Cannot get AES object length.";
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
        return "Error: Cannot generate AES key.";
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
        return "Error: AES decryption size calculation failed.";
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
        return "Error: AES decryption failed.";

    plainBytes.resize(plainLength);
    return QString::fromUtf8(plainBytes);
}