/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** main
*/

#include "Utils.hpp"
#include "Xor.hpp"

int main(int ac, char **av)
{
    (void)ac;
    (void)av;
    Utils utils;
    Xor xorAlgorithm;

    xorAlgorithm.cipher("You know nothing, Jon Snow", "576861742069732064656164206d6179206e6576657220646965", utils);
    xorAlgorithm.decipher("20070f2700071c6a4449060a490515164e4e12190b190011063c", "576861742069732064656164206d6179206e6576657220646965", utils);
    //utils.printHelp();
    return 0;
}
