/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** genKeys
*/

#include "Utils.hpp"
#include "RSA/Rsa.hpp"
#include <gmpxx.h>
#include <iostream>
#include <string>
#include <cstdlib>

// Convert a little-endian hexadecimal string to an mpz_class
static mpz_class from_le_hex(const std::string &s)
{
    if (s.empty() || s.find_first_not_of("0123456789abcdefABCDEF") != std::string::npos)
        throw std::string("Invalid hexadecimal number");
    std::string str = (s.size() % 2) ? "0" + s : s;
    std::string be;
    for (size_t i = str.size(); i >= 2; i -= 2)
        be += str.substr(i - 2, 2);
    return mpz_class(be, 16);
}

// Convert an mpz_class to a little-endian hexadecimal string
static std::string to_le_hex(const mpz_class &n)
{
    std::string be = n.get_str(16);
    if (be.size() % 2)
        be = "0" + be;
    std::string le;
    for (size_t i = be.size(); i >= 2; i -= 2)
        le += be.substr(i - 2, 2);
    return le;
}

int Rsa::rsa_generate(const std::string &ps, const std::string &qs)
{
    mpz_class p = from_le_hex(ps);
    mpz_class q = from_le_hex(qs);
    mpz_class n = p * q;

    // Carmichael : lambda(n) = lcm(p-1, q-1)
    mpz_class p1 = p - 1, q1 = q - 1, lambda;
    mpz_lcm(lambda.get_mpz_t(), p1.get_mpz_t(), q1.get_mpz_t());

    // e = plus grand nombre de Fermat premier tel que 1 < e < lambda et pgcd(e, lambda) = 1
    const unsigned long fermat[] = {65537, 257, 17, 5, 3};
    mpz_class e = 0;
    for (unsigned long f : fermat) {
        mpz_class c = f, g;
        mpz_gcd(g.get_mpz_t(), c.get_mpz_t(), lambda.get_mpz_t());
        if (c < lambda && g == 1) {
            e = c;
            break;
        }
    }
    if (e == 0)
        throw std::string("No valid public exponent");

    // d = e^-1 mod lambda
    mpz_class d;
    if (!mpz_invert(d.get_mpz_t(), e.get_mpz_t(), lambda.get_mpz_t()))
        throw std::string("Cannot compute private exponent");
    std::cout << "public key: "  << to_le_hex(e) << "-" << to_le_hex(n) << "\n";
    std::cout << "private key: " << to_le_hex(d) << "-" << to_le_hex(n) << "\n";
    return 0;
}

int Rsa::genKeys(const Utils &utils)
{
    std::string ps = utils.getPrimeP();
    std::string qs = utils.getPrimeQ();

    if (ps.empty() || qs.empty())
        throw std::string("Missing parameters for RSA key generation");
    return rsa_generate(ps, qs);
}
