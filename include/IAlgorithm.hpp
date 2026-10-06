/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** IAlgorithm
*/

#ifndef IALGORITHM_HPP_
#define IALGORITHM_HPP_

#include "Utils.hpp"

class IAlgorithm {
    public:
        virtual ~IAlgorithm() = default;
        virtual void cipher(const std::string &message, const std::string &key, Utils utils) = 0;
        virtual void decipher(const std::string &message, const std::string &key, Utils utils) = 0;
};

#endif /* !IALGORITHM_HPP_ */
