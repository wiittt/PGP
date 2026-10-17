/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** utils
*/

#include "Utils.hpp"
#include <iostream>
#include <iomanip>
#include <iterator>
#include <sstream>

// Function to convert a hexadecimal character to its corresponding integer value
unsigned char Utils::hexValue(char value) const
{
    if (value >= '0' && value <= '9')
        return value - '0';
    if (value >= 'a' && value <= 'f')
        return value - 'a' + 10;
    if (value >= 'A' && value <= 'F')
        return value - 'A' + 10;
    throw std::invalid_argument("Invalid hexadecimal input");
}

// Function to encode a string into its hexadecimal representation
std::string Utils::encodeHex(const std::string &value) const
{
    std::ostringstream result;

    result << std::hex << std::setfill('0');
    for (unsigned char byte : value)
        result << std::setw(2) << static_cast<unsigned int>(byte);
    return result.str();
}

std::string Utils::decodeHex(const std::string &value) const
{
    if (value.size() % 2 != 0)
        throw std::invalid_argument("Hexadecimal input must have an even length");

    std::string result;
    for (size_t i = 0; i < value.size(); i += 2)
        result += static_cast<char>((hexValue(value[i]) << 4) | hexValue(value[i + 1]));
    return result;
}

// Function to read the MESSAGE from stdin: one line in block mode, everything otherwise
std::string Utils::readMessage(void) const
{
    std::string message;

    if (blockMode)
        std::getline(std::cin, message);
    else
        message.assign(std::istreambuf_iterator<char>(std::cin), std::istreambuf_iterator<char>());
    return message;
}

std::string Utils::withoutLineEnding(const std::string &value) const
{
    std::string result = value;

    if (!result.empty() && result.back() == '\n')
        result.pop_back();
    if (!result.empty() && result.back() == '\r')
        result.pop_back();
    return result;
}

// Function to print the help message
void Utils::printHelp(void)
{
    std::cout << "USAGE" << std::endl;
    std::cout << "\t./my_pgp CRYPTO_SYSTEM MODE [OPTIONS] [key]\n" << std::endl;
    std::cout << "DESCRIPTION" << std::endl;
    std::cout << "Cipher or decipher MESSAGE using a given CRYPTO_SYSTEM. The MESSAGE is read from the standard input.\n" << std::endl;
    std::cout << "\tCRYPTO_SYSTEM" << std::endl;
    std::cout << "\t   \"xor\"\tcomputation using XOR algorithm" << std::endl;
    std::cout << "\t   \"aes\"\tcomputation using AES algorithm" << std::endl;
    std::cout << "\t   \"rsa\"\tcomputation using RSA algorithm" << std::endl;
    std::cout << "\t   \"paillier\"\tcomputation using PAILLIER algorithm" << std::endl;
    std::cout << "\t   \"pgp-xor\"\tcomputation using both RSA and XOR algorithm" << std::endl;
    std::cout << "\t   \"pgp-aes\"\tcomputation using both RSA and AES algorithm\n" << std::endl;
    std::cout << "\tMODE" << std::endl;
    std::cout << "\t   -c\t\tMESSAGE is clear and we want to cipher it" << std::endl;
    std::cout << "\t   -d\t\tMESSAGE is ciphered and we want to decipher it" << std::endl;
    std::cout << "\t   -g\t\tP Q RSA & Paillier: dont read a MESSAGE, but instead generate a public and private key" << std::endl;
    std::cout << "\t   pair from the prime number P and Q\n" << std::endl;
    std::cout << "\tOPTIONS" << std::endl;
    std::cout << "\t   -b\tfor XOR, AES and PGP, only works on one block. The MESSAGE and the symmetric" << std::endl;
    std::cout << "\t   key must be the same size\n" << std::endl;
    std::cout << "\tkey\t\tKey used to cipher/decipher MESSAGE (incompatible with -g MODE)" << std::endl;
}
