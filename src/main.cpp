/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** main
*/

#include "Utils.hpp"
#include "Xor.hpp"
#include <iostream>

static int dispatch(const Utils &u)
{
    switch (u.getAlgorithm()) {
        case ALGORITHM::XOR:
            return Xor().runXor(u);
        default:
            return 84;
    }
}

int main(int ac, char **av)
{
    (void)ac;
    Utils utils;

    if (utils.parsing(av) == EPITECH_ERR) {
        std::cerr << "Invalid arguments\n";
        return EPITECH_ERR;
    }
    return dispatch(utils);
}
