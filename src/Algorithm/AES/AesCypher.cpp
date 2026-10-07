/*
** EPITECH PROJECT, 2026
** pgp [WSL: Ubuntu]
** File description:
** AesCypher
*/

#include "AES/Aes.hpp"

////// Aes cyphering utils functions //////
std::vector<uint8_t> aes::AddRoundKey(const std::vector<uint8_t> &message,
    const std::vector<uint8_t> &key) const
{
    std::vector<uint8_t> result;
    for (size_t i = 0; i < message.size(); i++)
        result.push_back(message[i] ^ key[i]);
    return result;
}

std::vector<uint8_t> aes::subWord(const std::vector<uint8_t> &word) const
{
    std::vector<uint8_t> subedWord;

    if (word.size() != 4)
        return {};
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
        return {};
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
        return {};
    return {word[1], word[2], word[3], word[0]};
}

bool aes::shiftRowBytes(std::vector<std::vector<uint8_t>> &block, const size_t &byte) const
{
    if (block.size() != 4)
        return false;
    for (size_t i = 0; i < 4; i++)
        if (block[i].size() != 4)
            return false;
    uint8_t firstByte = block[0][byte];
    block[0][byte] = block[1][byte];
    block[1][byte] = block[2][byte];
    block[2][byte] = block[3][byte];
    block[3][byte] = firstByte;
    return true;
}

std::vector<std::vector<uint8_t>> aes::shiftRows(const std::vector<std::vector<uint8_t>> &block) const
{
    std::vector<std::vector<uint8_t>> shiftedBlock(block);

    if (block.size() != 4)
        return {};
    for (size_t i = 0; i < 4; i++) {
        for (size_t j = 0; j < i; j++)
            if (!shiftRowBytes(shiftedBlock, i))
                return {};
    }
    return shiftedBlock;
}

bool aes::rCon(std::vector<uint8_t> &word, const size_t &round) const
{
    if (word.size() != 4 || round >= 10)
        return false;
    word.at(0) = word.at(0) ^ RCON[round];
    return true;
}

std::vector<uint8_t> aes::xorWords(const std::vector<uint8_t> &word1, const std::vector<uint8_t> &word2) const
{
    std::vector<uint8_t> xored;

    for (size_t i = 0; i < 4; i++)
        xored.push_back(word1[i] ^ word2[i]);
    return xored;
}

bool aes::applyFunctionsExp(std::vector<uint8_t> &word, const size_t &round) const
{
    word = rotWord(word);
    word = subWord(word);
    rCon(word, round);
    return true;
}

std::vector<std::vector<uint8_t>> aes::keyExpansion(const std::vector<std::vector<uint8_t>> &key) const
{
    std::vector<std::vector<uint8_t>> expandedKey(key);
    size_t nk = key.size();
    size_t nr = nk + 6;

    if (nk != 4 && nk != 6 && nk != 8)
        return {};
    for (size_t i = nk; i < 4 * (nr + 1); i++) {
        expandedKey.push_back(expandedKey[i - 1]);
        if (i % nk == 0)
            applyFunctionsExp(expandedKey[i], ((i / nk) - 1));
        else if (nk == 8 && i % nk == 4) // AES-256 only: extra subWord in the middle of each 8 words
            expandedKey[i] = subWord(expandedKey[i]);
        expandedKey[i] = xorWords(expandedKey[i], expandedKey[i - nk]);
    }
    return expandedKey;
}

uint8_t aes::xtime(uint8_t byte) const
{
    bool bit = (byte & 0x80) != 0;

    byte = byte << 1;
    if (bit)
        byte = byte ^ 0x1B;
    return byte;
}

void aes::mixColumn(std::vector<uint8_t> &column) const
{
    uint8_t c0 = column[0];
    uint8_t c1 = column[1];
    uint8_t c2 = column[2];
    uint8_t c3 = column[3];

    uint8_t r0 = xtime(c0) ^ (xtime(c1) ^ c1) ^ c2 ^ c3;
    uint8_t r1 = c0 ^ xtime(c1) ^ (xtime(c2) ^ c2) ^ c3;
    uint8_t r2 = c0 ^ c1 ^ xtime(c2) ^ (xtime(c3) ^ c3);
    uint8_t r3 = (xtime(c0) ^ c0) ^ c1 ^ c2 ^ xtime(c3);

    column[0] = r0;
    column[1] = r1;
    column[2] = r2;
    column[3] = r3;
}

void aes::mixColumns(std::vector<std::vector<uint8_t>> &columns) const
{
    size_t size = columns.size();

    for (size_t i = 0; i < size; i++) {
        mixColumn(columns[i]);
    }
}
////// Aes cyphering utils functions //////



////// Aes use functions //////
std::vector<std::vector<uint8_t>> aes::aesCypherMsg(
    std::vector<std::vector<uint8_t>> key,
    std::vector<std::vector<uint8_t>> message) const
{
    std::vector<std::vector<uint8_t>> expandedKey = keyExpansion(key);
    size_t nr = key.size() + 6;

    if (expandedKey.empty())
        return {};
    for (size_t i = 0; i < 4; i++) {
        message[i] = xorWords(message[i], expandedKey[i]);
    }
    for (size_t r = 1; r < nr; r++) {
        message = subBytes(message);
        message = shiftRows(message);
        mixColumns(message);
        for (size_t i = 0; i < 4; i++) {
            message[i] = xorWords(message[i], expandedKey[r * 4 + i]);
        }
    }
    message = subBytes(message);
    message = shiftRows(message);
    for (size_t i = 0; i < 4; i++) {
        message[i] = xorWords(message[i], expandedKey[nr * 4 + i]);
    }
    return message;
}
////// Aes use functions //////