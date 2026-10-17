/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** main
*/

#include "Utils.hpp"
#include "XOR/Xor.hpp"
#include "AES/Aes.hpp"
#include "RSA/Rsa.hpp"
#include "PGP/Pgp.hpp"
#include "PAILLIER/Paillier.hpp"
#include <iostream>

static int dispatch(const Utils &u)
{
    switch (u.getAlgorithm()) {
        case ALGORITHM::XOR:
            return Xor().runXor(u);
        case ALGORITHM::AES:
            return aes().runAes(u);
        case ALGORITHM::RSA:
            if (u.getMode() == Mode::GENERATE)
                return Rsa().genKeys(u);
            return Rsa().runRsa(u);
        case ALGORITHM::PGP_XOR:
            return Pgp().runXor(u);
        case ALGORITHM::PGP_AES:
            return Pgp().runAes(u);
        case ALGORITHM::PAILLIER:
            if (u.getMode() == Mode::GENERATE)
                return Paillier().genKeys(u);
            return Paillier().runPaillier(u);
        default:
            return EPITECH_ERR;
    }
}

int main(int ac, char **av)
{
    (void)ac;
    Utils utils;

    if (utils.parsing(av) == EPITECH_ERR)
        return EPITECH_ERR;
    if (utils.isHelp())
        return 0;
    return dispatch(utils);
}
