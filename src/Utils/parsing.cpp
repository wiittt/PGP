/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** parsing
*/

#include "Utils.hpp"
#include <iostream>
#include <map>
#include <stdexcept>
#include <utility>

static bool checkCryptoSystem(const std::string &name, ALGORITHM &algorithm)
{
    static const std::map<std::string, ALGORITHM> table = {
        {"xor", ALGORITHM::XOR},
        {"aes", ALGORITHM::AES},
        {"rsa", ALGORITHM::RSA},
        {"pgp-xor", ALGORITHM::PGP_XOR},
        {"pgp-aes", ALGORITHM::PGP_AES},
        {"paillier", ALGORITHM::PAILLIER}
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

// Every number is given as little endian bytes, so it needs an even number of hex digits
static void checkHex(const std::string &value, const std::string &name)
{
    if (value.empty() || value.size() % 2 != 0
        || value.find_first_not_of("0123456789abcdefABCDEF") != std::string::npos)
        throw std::invalid_argument(name + " must be a hexadecimal number with an even number of digits");
}

// Function to split "LEFT<separator>RIGHT", the separator must appear exactly once
static std::pair<std::string, std::string> splitKey(const std::string &key, char separator, const std::string &format)
{
    const size_t pos = key.find(separator);

    if (pos == std::string::npos || key.find(separator, pos + 1) != std::string::npos)
        throw std::invalid_argument("key must be formatted as " + format);
    return {key.substr(0, pos), key.substr(pos + 1)};
}

static void checkSymmetricKey(const std::string &key, ALGORITHM algorithm)
{
    checkHex(key, "symmetric key");
    if (algorithm != ALGORITHM::AES && algorithm != ALGORITHM::PGP_AES)
        return;
    const size_t bytes = key.size() / 2;
    if (bytes != 16 && bytes != 24 && bytes != 32)
        throw std::invalid_argument("AES key must be 128, 192 or 256 bits long");
}

static RsaKey parseRsaKey(const std::string &value)
{
    const auto [exponent, modulus] = splitKey(value, '-', "EXPONENT-MODULUS");

    checkHex(exponent, "RSA exponent");
    checkHex(modulus, "RSA modulus");
    return {exponent, modulus};
}

void Utils::parseKey(const std::string &value)
{
    switch (algorithm) {
        case ALGORITHM::XOR:
        case ALGORITHM::AES:
            checkSymmetricKey(value, algorithm);
            key = value;
            break;
        case ALGORITHM::RSA:
            rsaKey = parseRsaKey(value);
            break;
        case ALGORITHM::PGP_XOR:
        case ALGORITHM::PGP_AES: {
            const auto [symmetric, rsa] = splitKey(value, ':', "SYMMETRIC_KEY:RSA_KEY");

            // When deciphering, the symmetric key is the one ciphered by RSA, so its size can't be checked
            if (mode == Mode::CIPHER)
                checkSymmetricKey(symmetric, algorithm);
            else
                checkHex(symmetric, "ciphered symmetric key");
            key = symmetric;
            rsaKey = parseRsaKey(rsa);
            break;
        }
        case ALGORITHM::PAILLIER:
            rsaKey = parseRsaKey(value);
            break;
        default:
            throw std::invalid_argument("unknown CRYPTO_SYSTEM");
    }
}

void Utils::parsePrimes(const std::vector<std::string> &values)
{
    if (algorithm != ALGORITHM::RSA && algorithm != ALGORITHM::PAILLIER )
        throw std::invalid_argument("-g is only available with rsa and pailler");
    if (blockMode)
        throw std::invalid_argument("-b cannot be used with -g");
    if (values.size() != 2)
        throw std::invalid_argument("-g expects two prime numbers P and Q");
    checkHex(values[0], "P");
    checkHex(values[1], "Q");
    primeP = values[0];
    primeQ = values[1];
}

// ./my_pgp CRYPTO_SYSTEM MODE [OPTIONS] [key], -b can be placed anywhere after MODE
void Utils::parseArguments(char **av)
{
    std::vector<std::string> values;

    if (av == nullptr || av[1] == nullptr)
        throw std::invalid_argument("missing CRYPTO_SYSTEM, see -h");
    if (std::string(av[1]) == "-h") {
        help = true;
        printHelp();
        return;
    }
    if (!checkCryptoSystem(av[1], algorithm))
        throw std::invalid_argument("unknown CRYPTO_SYSTEM \"" + std::string(av[1]) + "\"");
    if (av[2] == nullptr || !checkMode(av[2], mode))
        throw std::invalid_argument("MODE must be -c, -d or -g");
    for (size_t i = 3; av[i] != nullptr; i++) {
        const std::string arg = av[i];

        if (arg == "-b")
            blockMode = true;
        else if (!arg.empty() && arg[0] == '-')
            throw std::invalid_argument("unknown option \"" + arg + "\"");
        else
            values.push_back(arg);
    }
    if (mode == Mode::GENERATE) {
        parsePrimes(values);
        return;
    }
    if (values.empty())
        throw std::invalid_argument("missing key");
    if (values.size() > 1)
        throw std::invalid_argument("too many arguments");
    parseKey(values[0]);
}

int Utils::parsing(char **av)
{
    try {
        parseArguments(av);
    } catch (const std::invalid_argument &e) {
        std::cerr << "Invalid arguments: " << e.what() << std::endl;
        return EPITECH_ERR;
    }
    return 0;
}
