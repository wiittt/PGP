/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** xor
*/

#ifndef XOR_HPP_
#define XOR_HPP_

#include "IAlgorithm.hpp"
#include <string>

class Xor : public IAlgorithm {
    public:
        void cipher(const std::string &message, const std::string &key, Utils utils);
        void decipher(const std::string &message, const std::string &key, Utils utils);
        std::string withoutLineEnding(const std::string &value);
        std::string applyXor(const std::string &message, const std::string &key);
        std::string encodeHex(const std::string &value);
        int runXor(const Utils &utils);
        std::string readMessage(bool blockMode);
};

#endif /* !XOR_HPP_ */
