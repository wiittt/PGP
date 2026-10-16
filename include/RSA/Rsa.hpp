/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** Rsa
*/

#ifndef RSA_HPP_
#define RSA_HPP_

#include "Utils.hpp"
#include "IAlgorithm.hpp"

class Rsa : public IAlgorithm {
    public:
        void cipher(const std::string &message, const std::string &key, Utils utils);
        void decipher(const std::string &message, const std::string &key, Utils utils);
        int genKeys(const Utils &utils);
        int rsa_generate(const std::string &ps, const std::string &qs);
        int runRsa(const Utils &utils) const;

    private:
};

#endif /* !RSA_HPP_ */
