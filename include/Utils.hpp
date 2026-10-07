/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** Utils
*/

#ifndef UTILS_HPP_
#define UTILS_HPP_

#define EPITECH_ERR 84

#include <string>

enum ALGORITHM {
    NONE,
    XOR,
    AES,
    RSA,
    PGP_XOR, // Pas encore implémenté
    PGP_AES  // Pas encore implémenté
};
 
enum class Mode {
    NONE,
    CIPHER,
    DECIPHER,
    GENERATE  // Pas encore implémenté (RSA only)
};


class Utils {
    public:
        void printHelp(void);
        std::string decodeHex(const std::string &value);
        unsigned char hexValue(char value);
        int parsing(char **av);
        ALGORITHM getAlgorithm(void) const { return algorithm; }
        Mode getMode(void) const { return mode; }
        bool isBlockMode(void) const { return blockMode; }
        std::string getKey(void) const { return key; }
    
    private:
        ALGORITHM algorithm = ALGORITHM::NONE;
        Mode mode = Mode::NONE;
        bool blockMode = false;
        bool help = false;
        std::string key = "576861742069732064656164206d6179206e6576657220646965"; // Que pour xor / aes / rsa
};

#endif /* !UTILS_HPP_ */
