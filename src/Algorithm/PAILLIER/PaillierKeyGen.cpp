/*
** EPITECH PROJECT, 2026
** pgp [WSL: Ubuntu]
** File description:
** PaillierKeyGen
*/

#include "PAILLIER/Paillier.hpp"
#include <iostream>
#include <stdexcept>

int Paillier::genKeys(const Utils &utils) const
{
    try {
        mpz_class p = Rsa::from_le_hex(utils.getPrimeP());
        mpz_class q = Rsa::from_le_hex(utils.getPrimeQ());
        mpz_class n = p * q;
        mpz_class p1 = p - 1;
        mpz_class q1 = q - 1;
        mpz_class phi = p1 * q1;
        mpz_class lambda;
        mpz_class gcd;

        mpz_gcd(gcd.get_mpz_t(), n.get_mpz_t(), phi.get_mpz_t());
        if (p == q || gcd != 1)
            throw std::invalid_argument("P and Q must be distinct");
        mpz_lcm(lambda.get_mpz_t(), p1.get_mpz_t(), q1.get_mpz_t());
        std::cout << "public key: " << Rsa::to_le_hex(n + 1) << "-" << Rsa::to_le_hex(n) << "\n";
        std::cout << "private key: " << Rsa::to_le_hex(lambda) << "-" << Rsa::to_le_hex(n) << "\n";
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return EPITECH_ERR;
    }
    return 0;
}