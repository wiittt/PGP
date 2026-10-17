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
    mpz_class r;
    mpz_class g;

    rng.seed(std::random_device{}()); // nombre de 32 bits donc 4 mld de possibiliés -> possible de déchiffrer et pas besoin de lambda...
    do {
        r = rng.get_z_range(n - 1) + 1;
        mpz_gcd(g.get_mpz_t(), r.get_mpz_t(), n.get_mpz_t());
    } while (g != 1); // tant qu'un facteur commun entre r et n existe (lambda ne peut pas filtrer le bruit sinon)
    return r;
}


std::string Paillier::cipher(const std::string &message, const RsaKey &key, const Utils &utils) const
{
    mpz_class g = Rsa::from_le_hex(key.exponent); // n + 1
    mpz_class n = Rsa::from_le_hex(key.modulus); // p * q
    mpz_class n2 = n * n;
    mpz_class m = Rsa::from_le_hex(utils.encodeHex(message));

    if (m >= n)
        throw std::invalid_argument("Message is too long for this key");
    return Rsa::to_le_hex(powerMod(g, m, n2) * powerMod(randomCoprime(n), n, n2) % n2); // c = g^m * r^n % n² (modulo pour garder la taille en dessous de n)
} //       (g^m encapsule le msg dans (1 + msg * n))        (ajout du bruit en utilisant un random (1 à n - 1) par dessus le msg encapsulé)


std::string Paillier::decipher(const std::string &message, const RsaKey &key, const Utils &utils) const
{
    mpz_class lambda = Rsa::from_le_hex(key.exponent);
    mpz_class n = Rsa::from_le_hex(key.modulus);
    mpz_class n2 = n * n;
    mpz_class c = Rsa::from_le_hex(message);
    mpz_class µ;

    if (!mpz_invert(µ.get_mpz_t(), lambda.get_mpz_t(), n.get_mpz_t())) // Calcul de µ (l'inverse de lambda)
        throw std::invalid_argument("Invalid private key");
    mpz_class l = (powerMod(c, lambda, n2) - 1) / n; // On retire le "bruit" du random avec ^ lambda et désencapsule le msg (1 + msg * n)
    return utils.decodeHex(Rsa::to_le_hex(l * µ % n)); // On multiplie le msg filtré par µ qui annule ^ lambda
}


int Paillier::runPaillier(const Utils &utils) const
{
     try {
        const std::string input = utils.withoutLineEnding(utils.readMessage());
        const struct RsaKey key = utils.getRsaKey();

        if (utils.getMode() == Mode::CIPHER)
            std::cout << cipher(input, key, utils) << std::endl;
        else if (utils.getMode() == Mode::DECIPHER)
            std::cout << decipher(input, key, utils) << std::endl;
        else
            return EPITECH_ERR;
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return EPITECH_ERR;
    }
    return 0;
}