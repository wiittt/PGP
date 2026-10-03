/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** Utils
*/

#ifndef UTILS_HPP_
#define UTILS_HPP_

#include <string>

class Utils {
    public:
        void printHelp(void);
        std::string decodeHex(const std::string &value);
        unsigned char hexValue(char value);
};

#endif /* !UTILS_HPP_ */
