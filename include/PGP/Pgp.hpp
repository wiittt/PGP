/*
** EPITECH PROJECT, 2026
** pgp [WSL: Ubuntu]
** File description:
** Pgp
*/

#ifndef PGP_HPP_
#define PGP_HPP_

#include "Utils.hpp"

class Pgp {
    public:
        Pgp() = default;
        ~Pgp() = default;
        int runXor(const Utils &utils) const;
        int runAes(const Utils &utils) const;
};

#endif /* !PGP_HPP_ */
