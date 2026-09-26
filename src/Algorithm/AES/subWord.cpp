/*
** EPITECH PROJECT, 2026
** pgp [WSL: Ubuntu]
** File description:
** subWord
*/

#include "AES/Aes.hpp"

std::vector<unsigned char> aes::AddRoundKey(const std::vector<unsigned char> &message,
    const std::vector<unsigned char> &key) const
{
    std::vector<unsigned char> result;
    for (size_t i = 0; i < message.size(); i++)
        result.push_back(message[i] ^ key[i]);
    return result;
}

std::vector<uint8_t> aes::subWord(const std::vector<uint8_t> &word) const
{
    std::vector<uint8_t> subedWord;

    if (word.size() != 4)
        return std::vector<uint8_t>();
    for (size_t i = 0; i < 4; i++) {
        subedWord.push_back(SBOX[word[i]]);
    }
    return subedWord;
}

std::vector<std::vector<uint8_t>> aes::subBytes(const std::vector<std::vector<uint8_t>> &block) const
{
    std::vector<std::vector<uint8_t>> subedBlock;
    std::vector<uint8_t> word;

    if (block.size() != 4)
        return subedBlock;
    for (size_t i = 0; i < 4; i++) {
        word = subWord(block[i]);
        if (word.empty())
            return std::vector<std::vector<uint8_t>>();
        subedBlock.push_back(word);
    }
    return subedBlock;
}

std::vector<uint8_t> aes::rotWord(const std::vector<uint8_t> &word) const
{
    if (word.size() != 4)
        return std::vector<uint8_t>();
    return {word[1], word[2], word[3], word[0]};
}

