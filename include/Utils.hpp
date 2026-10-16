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
#include <vector>

enum ALGORITHM {
    NONE,
    XOR,
    AES,
    RSA,
    PGP_XOR,
    PGP_AES
};
 
enum class Mode {
    NONE,
    CIPHER,
    DECIPHER,
    GENERATE  // Pas encore implémenté (RSA only)
};

// Nombres hexadécimaux en little endian, tels que donnés en argument
struct RsaKey {
    std::string exponent; // e (clé publique) ou d (clé privée)
    std::string modulus;  // n
};

class Utils {
    public:
        void printHelp(void);
        std::string decodeHex(const std::string &value) const;
        std::string encodeHex(const std::string &value) const;
        unsigned char hexValue(char value) const;
        std::string readMessage(void) const;
        std::string withoutLineEnding(const std::string &value) const;
        int parsing(char **av);
        ALGORITHM getAlgorithm(void) const { return algorithm; }
        Mode getMode(void) const { return mode; }
        bool isBlockMode(void) const { return blockMode; }
        bool isHelp(void) const { return help; }
        std::string getKey(void) const { return key; }
        RsaKey getRsaKey(void) const { return rsaKey; }
        std::string getPrimeP(void) const { return primeP; }
        std::string getPrimeQ(void) const { return primeQ; }

    private:
        void parseArguments(char **av);
        void parseKey(const std::string &value);
        void parsePrimes(const std::vector<std::string> &values);

        ALGORITHM algorithm = ALGORITHM::NONE;
        Mode mode = Mode::NONE;
        bool blockMode = false;
        bool help = false;
        std::string key;    // Clé symétrique : xor / aes, ou partie SYMMETRIC_KEY de pgp (chiffrée par RSA en -d)
        RsaKey rsaKey;      // rsa, ou partie RSA_KEY de pgp
        std::string primeP; // -g uniquement
        std::string primeQ; // -g uniquement
};

#endif /* !UTILS_HPP_ */
