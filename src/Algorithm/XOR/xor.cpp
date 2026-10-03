/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** xor
*/

#include "Xor.hpp"
#include "Utils.hpp"
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

std::string Xor::withoutLineEnding(const std::string &value)
{
    std::string result = value;
    if (!result.empty() && result.back() == '\n')
        result.pop_back();
    if (!result.empty() && result.back() == '\r')
        result.pop_back();
    return result;
}

std::string Xor::applyXor(const std::string &message, const std::string &key)
{
    if (key.empty())
        throw std::invalid_argument("The XOR key cannot be empty");

    std::string result(message.size(), '\0');
    for (size_t i = 0; i < message.size(); ++i)
        result[i] = message[i] ^ key[i % key.size()];
    return result;
}

std::string Xor::encodeHex(const std::string &value)
{
    std::ostringstream result;
    result << std::hex << std::setfill('0');
    for (unsigned char byte : value)
        result << std::setw(2) << static_cast<unsigned int>(byte);
    return result.str();
}

void Xor::cipher(const std::string &message, const std::string &key, Utils utils) {
    const std::string input = withoutLineEnding(message);
    const std::string reversedInput(input.rbegin(), input.rend());
    std::cout << encodeHex(applyXor(reversedInput, utils.decodeHex(key))) << std::endl;
}

void Xor::decipher(const std::string &message, const std::string &key, Utils utils) {
    const std::string input = utils.decodeHex(withoutLineEnding(message));
    const std::string result = applyXor(input, utils.decodeHex(key));
    std::cout << std::string(result.rbegin(), result.rend()) << std::endl;
}
