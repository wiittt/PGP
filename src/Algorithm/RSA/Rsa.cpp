/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** Rsa
*/

#include "RSA/Rsa.hpp"
#include <iostream>

// RSA (Rivest–Shamir–Adleman)
// Cipher et decipher des messages en fonctions des clés private / public

static std::string readMessage(bool blockMode)
{
    std::string message;

    if (blockMode)
        std::getline(std::cin, message);
    else
        message.assign(std::istreambuf_iterator<char>(std::cin), std::istreambuf_iterator<char>());
    return message;
}

static std::string withoutLineEnding(const std::string &value)
{
    std::string result = value;

    if (!result.empty() && result.back() == '\n')
        result.pop_back();
    if (!result.empty() && result.back() == '\r')
        result.pop_back();
    return result;
}

void Rsa::cipher(const std::string &message, const std::string &key, Utils utils)
{
    (void)message;
    (void)key;
    (void)utils;
    return;
}
        

void Rsa::decipher(const std::string &message, const std::string &key, Utils utils)
{
    (void)message;
    (void)key;
    (void)utils;
    return;
}

int Rsa::runRsa(const Utils &utils) const
{
    Rsa rsa;

    try {
        const std::string input = withoutLineEnding(readMessage(utils.isBlockMode()));
        const std::string key = utils.decodeHex(utils.getKey());

        if (utils.getMode() == Mode::CIPHER)
            rsa.cipher(input, key, utils);
        else if (utils.getMode() == Mode::DECIPHER)
            rsa.decipher(input, key, utils);
        else
            return EPITECH_ERR;
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return EPITECH_ERR;
    }
    return 0;
}
