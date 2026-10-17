/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** Rsa
*/

#ifndef RSA_HPP_
#define RSA_HPP_

#include "Utils.hpp"
#include <gmpxx.h>

class Rsa {
    public:
        std::string cipher(const std::string &message, const struct RsaKey &key, Utils utils);
        std::string decipher(const std::string &message, const struct RsaKey &key, Utils utils);
        int genKeys(const Utils &utils);
        int rsa_generate(const std::string &ps, const std::string &qs);
        int runRsa(const Utils &utils) const;
        static mpz_class from_le_hex(const std::string &s);
        static std::string to_le_hex(const mpz_class &n);
};

mpz_class powerMod(const mpz_class &base, const mpz_class &exp, const mpz_class &mod);

#endif /* !RSA_HPP_ */
