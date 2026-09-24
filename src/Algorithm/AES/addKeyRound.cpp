/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** addKeyRound
*/

#include <vector>
#include <cstddef>
#include <cstdint>

std::vector<unsigned char> AddRoundKey(const std::vector<unsigned char> &message, const std::vector<unsigned char> &key)
{
    std::vector<unsigned char> result;
    for (size_t i = 0; i < message.size(); i++)
        result.push_back(message[i] ^ key[i]);
    return result;
}
