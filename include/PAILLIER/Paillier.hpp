/*
** EPITECH PROJECT, 2026
** pgp [WSL: Ubuntu]
** File description:
** Paillier
*/

#ifndef PAILLIER_HPP_
#define PAILLIER_HPP_
#include "RSA/Rsa.hpp"

class Paillier {
    public:
        std::string cipher(const std::string &message, const struct RsaKey &key, const Utils &utils) const;
        std::string decipher(const std::string &message, const struct RsaKey &key, const Utils &utils) const;
        int runPaillier(const Utils &utils) const;
        int genKeys(const Utils &utils) const;

};

#endif /* !PAILLIER_HPP_ */
