/*
** EPITECH PROJECT, 2026
** G-CNA-500-PAR-5-1-mypgp-14
** File description:
** xor
*/

#include "XOR/Xor.hpp"
#include "Utils.hpp"
#include <iostream>
#include <stdexcept>

// Function to apply XOR operation between the message and the decoded key
std::string Xor::applyXor(const std::string &message, const std::string &key)
{
    if (key.empty())
        throw std::invalid_argument("The XOR key cannot be empty");

    std::string result(message.size(), '\0');
    for (size_t i = 0; i < message.size(); ++i)
        result[i] = message[i] ^ key[i % key.size()];
    return result;
}

// Function to cipher a message using XOR and a given key
std::string Xor::cipher(const std::string &message, const std::string &key, Utils utils) {
    const std::string input = utils.withoutLineEnding(message);
    const std::string reversedInput(input.rbegin(), input.rend());
    return utils.encodeHex(applyXor(reversedInput, utils.decodeHex(key)));
}

// Function to decipher a message using XOR and a given key
std::string Xor::decipher(const std::string &message, const std::string &key, Utils utils) {
    const std::string input = utils.decodeHex(utils.withoutLineEnding(message));
    const std::string result = applyXor(input, utils.decodeHex(key));
    return std::string(result.rbegin(), result.rend());
}

int Xor::runXor(const Utils &u)
{
    Xor algo;
    const std::string message = u.readMessage();
 
    try {
        if (u.getMode() == Mode::CIPHER)
            std::cout << algo.cipher(message, u.getKey(), u) << std::endl;
        else if (u.getMode() == Mode::DECIPHER)
            std::cout << algo.decipher(message, u.getKey(), u) << std::endl;
        else
            return EPITECH_ERR;
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
        return EPITECH_ERR;
    }
    return 0;
}
