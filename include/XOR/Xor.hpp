/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** xor
*/

#ifndef XOR_HPP_
#define XOR_HPP_

#include "Utils.hpp"
#include <string>

class Xor {
    public:
        std::string cipher(const std::string &message, const std::string &key, Utils utils);
        std::string decipher(const std::string &message, const std::string &key, Utils utils);
        std::string applyXor(const std::string &message, const std::string &key);
        int runXor(const Utils &utils);
};

#endif /* !XOR_HPP_ */
