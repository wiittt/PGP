/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** utils
*/

#include "Utils.hpp"
#include "iostream"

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
    std::cout << "\t   \"pgp-xor\"\tcomputation using both RSA and XOR algorithm" << std::endl;
    std::cout << "\t   \"pgp-aes\"\tcomputation using both RSA and AES algorithm\n" << std::endl;
    std::cout << "\tMODE" << std::endl;
    std::cout << "\t   -c\t\tMESSAGE is clear and we want to cipher it" << std::endl;
    std::cout << "\t   -d\t\tMESSAGE is ciphered and we want to decipher it" << std::endl;
    std::cout << "\t   -g\t\tP Q RSA only: dont read a MESSAGE, but instead generate a public and private key" << std::endl;
    std::cout << "\t   pair from the prime number P and Q\n" << std::endl;
    std::cout << "\tOPTIONS" << std::endl;
    std::cout << "\t   -b\tfor XOR, AES and PGP, only works on one block. The MESSAGE and the symmetric" << std::endl;
    std::cout << "\t   key must be the same size\n" << std::endl;
    std::cout << "\tkey\t\tKey used to cipher/decipher MESSAGE (incompatible with -g MODE)" << std::endl;
}