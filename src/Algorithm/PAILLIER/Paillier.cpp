/*
** EPITECH PROJECT, 2026
** pgp [WSL: Ubuntu]
** File description:
** Paillier
*/

#include "PAILLIER/Paillier.hpp"
#include <random>
#include <iostream>

static mpz_class randomCoprime(const mpz_class &n)
{
    gmp_randclass rng(gmp_randinit_default);
    mpz_class r, g;

    rng.seed(std::random_device{}());
    do {
        r = rng.get_z_range(n - 1) + 1;
        mpz_gcd(g.get_mpz_t(), r.get_mpz_t(), n.get_mpz_t());
    } while (g != 1);
    return r;
}

// c = g^m * r^n mod n²
std::string Paillier::cipher(const std::string &message, const RsaKey &key, const Utils &utils) const
{
    mpz_class g = Rsa::from_le_hex(key.exponent);
    mpz_class n = Rsa::from_le_hex(key.modulus);
    mpz_class n2 = n * n;
    mpz_class m = Rsa::from_le_hex(utils.encodeHex(message));

    if (m >= n)
        throw std::invalid_argument("Message is too long for this key");
    return Rsa::to_le_hex(powerMod(g, m, n2) * powerMod(randomCoprime(n), n, n2) % n2);
}

int Paillier::runPaillier(const Utils &utils) const
{
     try {
        const std::string input = utils.withoutLineEnding(utils.readMessage());
        const struct RsaKey key = utils.getRsaKey();

        if (utils.getMode() == Mode::CIPHER)
            std::cout << cipher(input, key, utils) << std::endl;
        //else if (utils.getMode() == Mode::DECIPHER)
        //    std::cout << decipher(input, key, utils) << std::endl;
        else
            return EPITECH_ERR;
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return EPITECH_ERR;
    }
    return 0;
}