/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** Aes
*/

#include "AES/Aes.hpp"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <sstream>
#include <stdexcept>

static std::string readMessage(bool blockMode)
{
    std::string message;

    if (blockMode)
        std::getline(std::cin, message);
    else
        message.assign(std::istreambuf_iterator<char>(std::cin), std::istreambuf_iterator<char>());
    return message;
}

static std::string withoutLineEnding(const std::string &value)
{
    std::string result = value;

    if (!result.empty() && result.back() == '\n')
        result.pop_back();
    if (!result.empty() && result.back() == '\r')
        result.pop_back();
    return result;
}

static std::string encodeHex(const std::string &value)
{
    std::ostringstream result;

    result << std::hex << std::setfill('0');
    for (unsigned char byte : value)
        result << std::setw(2) << static_cast<unsigned int>(byte);
    return result.str();
}

static void checkKeySize(const std::string &key)
{
    if (key.size() != 16 && key.size() != 24 && key.size() != 32)
        throw std::invalid_argument("AES key must be 128, 192 or 256 bits long");
}

////// Aes conversion functions //////
// The matrix is created column by column. Numbers (key and ciphered message) are in little endian,
// so each column is reversed, while a clear message is a sequence of bytes taken as it is
std::vector<std::vector<uint8_t>> aes::toMatrix(const std::string &bytes, bool isNumber) const
{
    std::vector<std::vector<uint8_t>> matrix;

    for (size_t i = 0; i + 4 <= bytes.size(); i += 4) {
        std::vector<uint8_t> column(bytes.begin() + i, bytes.begin() + i + 4);

        if (isNumber)
            std::reverse(column.begin(), column.end());
        matrix.push_back(column);
    }
    return matrix;
}

std::string aes::fromMatrix(const std::vector<std::vector<uint8_t>> &matrix, bool isNumber) const
{
    std::string bytes;

    for (const std::vector<uint8_t> &column : matrix) {
        if (isNumber)
            bytes.append(column.rbegin(), column.rend());
        else
            bytes.append(column.begin(), column.end());
    }
    return bytes;
}
////// Aes conversion functions //////



////// Aes use functions //////
// Function to cipher a message block by block, the last block is padded with zeros
std::string aes::cypherMessage(const std::string &message, const std::string &key, bool blockMode) const
{
    std::string data = message;
    std::string result;

    checkKeySize(key);
    if (blockMode && data.size() != BLOCK_SIZE)
        throw std::invalid_argument("In block mode, the message must be 16 bytes long");
    if (data.size() % BLOCK_SIZE != 0)
        data.append(BLOCK_SIZE - data.size() % BLOCK_SIZE, '\0');

    const std::vector<std::vector<uint8_t>> keyMatrix = toMatrix(key, true);
    for (size_t i = 0; i < data.size(); i += BLOCK_SIZE)
        result += fromMatrix(aesCypherMsg(keyMatrix, toMatrix(data.substr(i, BLOCK_SIZE), false)), true);
    return result;
}

// Function to decipher a message block by block, the zero padding of the last block is removed
std::string aes::decypherMessage(const std::string &message, const std::string &key, bool blockMode) const
{
    std::string result;

    checkKeySize(key);
    if (message.size() % BLOCK_SIZE != 0 || (blockMode && message.size() != BLOCK_SIZE))
        throw std::invalid_argument("The ciphered message must be made of 16 bytes blocks");

    const std::vector<std::vector<uint8_t>> keyMatrix = toMatrix(key, true);
    for (size_t i = 0; i < message.size(); i += BLOCK_SIZE)
        result += fromMatrix(aesDecypherMsg(keyMatrix, toMatrix(message.substr(i, BLOCK_SIZE), true)), false);
    if (!blockMode)
        while (!result.empty() && result.back() == '\0')
            result.pop_back();
    return result;
}

int aes::runAes(const Utils &utils) const
{
    try {
        const std::string input = withoutLineEnding(readMessage(utils.isBlockMode()));
        const std::string key = utils.decodeHex(utils.getKey());

        if (utils.getMode() == Mode::CIPHER)
            std::cout << encodeHex(cypherMessage(input, key, utils.isBlockMode())) << std::endl;
        else if (utils.getMode() == Mode::DECIPHER)
            std::cout << decypherMessage(utils.decodeHex(input), key, utils.isBlockMode()) << std::endl;
        else
            return EPITECH_ERR;
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return EPITECH_ERR;
    }
    return 0;
}
////// Aes use functions //////
