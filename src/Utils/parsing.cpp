/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** parsing
*/

#include "Utils.hpp"
#include <map>

static bool checkCryptoSystem(const std::string &name, ALGORITHM &algorithm)
{
    static const std::map<std::string, ALGORITHM> table = {
        {"xor", ALGORITHM::XOR},
        {"aes", ALGORITHM::AES},
        {"rsa", ALGORITHM::RSA}
    };
    auto it = table.find(name);
 
    algorithm = (it == table.end()) ? ALGORITHM::NONE : it->second;
    return it != table.end();
}

static bool checkMode(const std::string &opt, Mode &mode)
{
    if (opt == "-c")
        mode = Mode::CIPHER;
    else if (opt == "-d")
        mode = Mode::DECIPHER;
    else if (opt == "-g")
        mode = Mode::GENERATE;
    else
        mode = Mode::NONE;
    return mode != Mode::NONE;
}

int Utils::parsing(char **av)
{
    if (av == nullptr || av[1] == nullptr)
        return EPITECH_ERR;
    if (std::string(av[1]) == "-h") {
        Utils::printHelp();
        return 0;
    }
    if (!checkCryptoSystem(av[1], algorithm) || av[2] == nullptr || !checkMode(av[2], mode))
        return EPITECH_ERR;
    return 0;
}
