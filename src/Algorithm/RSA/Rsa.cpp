/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** Rsa
*/

#include "RSA/Rsa.hpp"
#include <gmpxx.h>
#include <iostream>
#include <iomanip>

// RSA (Rivest–Shamir–Adleman)
// Cipher et decipher des messages en fonctions des clés private / public

mpz_class powerMod(const mpz_class &base, const mpz_class &exp, const mpz_class &mod)
{
    mpz_class res;

    mpz_powm(res.get_mpz_t(), base.get_mpz_t(), exp.get_mpz_t(), mod.get_mpz_t());
    return res;
}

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

void Rsa::cipher(const std::string &message, const struct RsaKey &key, Utils utils)
{
    mpz_class e = from_le_hex(key.exponent);
    mpz_class N = from_le_hex(key.modulus);
    mpz_class M = from_le_hex(utils.encodeHex(message));
    mpz_class C = powerMod(M, e, N);
    std::cout << to_le_hex(C) << std::endl;
}

void Rsa::decipher(const std::string &message, const struct RsaKey &key, Utils utils)
{
    mpz_class d = from_le_hex(key.exponent);
    mpz_class N = from_le_hex(key.modulus);
    mpz_class C = from_le_hex(message);
    mpz_class M = powerMod(C, d, N);
    std::cout << utils.decodeHex(to_le_hex(M)) << std::endl;
}

int Rsa::runRsa(const Utils &utils) const
{
    Rsa rsa;

    try {
        const std::string input = withoutLineEnding(readMessage(utils.isBlockMode()));
        const struct RsaKey key = utils.getRsaKey();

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
