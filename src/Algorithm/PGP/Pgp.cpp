/*
** EPITECH PROJECT, 2026
** pgp [WSL: Ubuntu]
** File description:
** Pgp
*/

#include "PGP/Pgp.hpp"
#include "XOR/Xor.hpp"
#include "AES/Aes.hpp"
#include "RSA/Rsa.hpp"
#include <iostream>

int Pgp::runXor(const Utils &u) const
{
    Xor xorAlgo;
    Rsa rsa;
    const std::string message = u.readMessage();

    try {
        if (u.getMode() == Mode::CIPHER) {
            const std::string cipheredKey = rsa.cipher(u.decodeHex(u.getKey()), u.getRsaKey(), u);
            const std::string cipheredMessage = xorAlgo.cipher(message, u.getKey(), u);

            std::cout << cipheredKey << '\n' << cipheredMessage << std::endl;
        } else if (u.getMode() == Mode::DECIPHER) {
            const std::string symKey = rsa.decipher(u.getKey(), u.getRsaKey(), u);

            std::cout << xorAlgo.decipher(message, u.encodeHex(symKey), u) << std::endl;
        } else
            return EPITECH_ERR;
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return EPITECH_ERR;
    }
    return 0;
}

int Pgp::runAes(const Utils &u) const
{
    aes aesAlgo;
    Rsa rsa;
    const std::string message = u.withoutLineEnding(u.readMessage());

    try {
        if (u.getMode() == Mode::CIPHER) {
            const std::string symKey = u.decodeHex(u.getKey());
            const std::string cipheredKey = rsa.cipher(symKey, u.getRsaKey(), u);
            const std::string cipheredMessage = aesAlgo.cypherMessage(message, symKey, u.isBlockMode());

            std::cout << cipheredKey << '\n' << u.encodeHex(cipheredMessage) << std::endl;
        } else if (u.getMode() == Mode::DECIPHER) {
            const std::string symKey = rsa.decipher(u.getKey(), u.getRsaKey(), u);

            std::cout << aesAlgo.decypherMessage(u.decodeHex(message), symKey, u.isBlockMode()) << std::endl;
        } else
            return EPITECH_ERR;
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return EPITECH_ERR;
    }
    return 0;
}
