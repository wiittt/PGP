/*
** EPITECH PROJECT, 2026
** pgp [WSL: Ubuntu]
** File description:
** AesDecypher
*/

#include "AES/Aes.hpp"

////// Aes decyphering utils functions //////
std::vector<uint8_t> aes::invSubWord(const std::vector<uint8_t> &word) const
{
    std::vector<uint8_t> subedWord;

    if (word.size() != 4)
        return {};
    for (size_t i = 0; i < 4; i++) {
        subedWord.push_back(INV_SBOX[word[i]]);
    }
    return subedWord;
}

std::vector<std::vector<uint8_t>> aes::invSubBytes(const std::vector<std::vector<uint8_t>> &block) const
{
    std::vector<std::vector<uint8_t>> subedBlock;
    std::vector<uint8_t> word;

    if (block.size() != 4)
        return {};
    for (size_t i = 0; i < 4; i++) {
        word = invSubWord(block[i]);
        if (word.empty())
            return std::vector<std::vector<uint8_t>>();
        subedBlock.push_back(word);
    }
    return subedBlock;
}

bool aes::invShiftRowBytes(std::vector<std::vector<uint8_t>> &block, const size_t &byte) const
{
    if (block.size() != 4)
        return false;
    for (size_t i = 0; i < 4; i++) {
        if (block[i].size() != 4)
            return false;
    }
    uint8_t lastByte = block[3][byte];
    block[3][byte] = block[2][byte];
    block[2][byte] = block[1][byte];
    block[1][byte] = block[0][byte];
    block[0][byte] = lastByte;
    return true;
}

std::vector<std::vector<uint8_t>> aes::invShiftRows(const std::vector<std::vector<uint8_t>> &block) const
{
    std::vector<std::vector<uint8_t>> shiftedBlock(block);

    if (block.size() != 4)
        return {};
    for (size_t i = 0; i < 4; i++) {
        for (size_t j = 0; j < i; j++) {
            if (!invShiftRowBytes(shiftedBlock, i))
                return {};
        }
    }
    return shiftedBlock;
}

void aes::invMixColumn(std::vector<uint8_t> &column) const
{
    uint8_t c0 = column[0];
    uint8_t c1 = column[1];
    uint8_t c2 = column[2];
    uint8_t c3 = column[3];
    uint8_t c0x2 = xtime(c0);
    uint8_t c0x4 = xtime(c0x2);
    uint8_t c0x8 = xtime(c0x4);
    uint8_t c1x2 = xtime(c1);
    uint8_t c1x4 = xtime(c1x2);
    uint8_t c1x8 = xtime(c1x4);
    uint8_t c2x2 = xtime(c2);
    uint8_t c2x4 = xtime(c2x2);
    uint8_t c2x8 = xtime(c2x4);
    uint8_t c3x2 = xtime(c3);
    uint8_t c3x4 = xtime(c3x2);
    uint8_t c3x8 = xtime(c3x4);
    
    uint8_t r0 = (c0x8 ^ c0x4 ^ c0x2) ^ (c1x8 ^ c1x2 ^ c1) ^ (c2x8 ^ c2x4 ^ c2) ^ (c3x8 ^ c3);
    uint8_t r1 = (c0x8 ^ c0) ^ (c1x8 ^ c1x4 ^ c1x2) ^ (c2x8 ^ c2x2 ^ c2) ^ (c3x8 ^ c3x4 ^ c3);
    uint8_t r2 = (c0x8 ^ c0x4 ^ c0) ^ (c1x8 ^ c1) ^ (c2x8 ^ c2x4 ^ c2x2) ^ (c3x8 ^ c3x2 ^ c3);
    uint8_t r3 = (c0x8 ^ c0x2 ^ c0) ^ (c1x8 ^ c1x4 ^ c1) ^ (c2x8 ^ c2) ^ (c3x8 ^ c3x4 ^ c3x2);
    column[0] = r0;
    column[1] = r1;
    column[2] = r2;
    column[3] = r3;
}

void aes::invMixColumns(std::vector<std::vector<uint8_t>> &columns) const
{
    size_t size = columns.size();

    for (size_t i = 0; i < size; i++) {
        invMixColumn(columns[i]);
    }
}
////// Aes decyphering utils functions //////



////// Aes use functions //////
std::vector<std::vector<uint8_t>> aes::aesDecypherMsg(
    std::vector<std::vector<uint8_t>> key,
    std::vector<std::vector<uint8_t>> message) const
{
    std::vector<std::vector<uint8_t>> expandedKey = keyExpansion(key);
    size_t nr = key.size() + 6;

    if (expandedKey.empty())
        return {};
    for (size_t i = 0; i < 4; i++) {
        message[i] = xorWords(message[i], expandedKey[nr * 4 + i]);
    }
    message = invShiftRows(message);
    message = invSubBytes(message);
    for (size_t r = nr - 1; r > 0; r--) {
        for (size_t i = 0; i < 4; i++) {
            message[i] = xorWords(message[i], expandedKey[r * 4 + i]);
        }
        invMixColumns(message);
        message = invShiftRows(message);
        message = invSubBytes(message);
    }
    for (size_t i = 0; i < 4; i++) {
        message[i] = xorWords(message[i], expandedKey[i]);
    }
    return message;
}
////// Aes use functions //////
