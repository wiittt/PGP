# Algorithms in this project

This project includes a few common cryptographic algorithms. Each one is used for a different purpose and has different strengths.

## 1. XOR

- Purpose: simple symmetric encryption.
- How it works: each byte of the message is combined with the matching byte of a key using XOR.
- Strength: very easy to implement, but not secure for real-world use because a repeated key can be cracked quickly.
- In this project: used as a lightweight cipher and as the symmetric part of PGP-XOR.

## 2. AES

- Purpose: modern block cipher.
- How it works: data is split into blocks, then processed through rounds of substitution, shifting, mixing, and key addition.
- Strength: strong and widely used; supports 128, 192, and 256-bit keys.
- In this project: used for AES encryption and decryption, with optional block mode.

## 3. RSA

- Purpose: asymmetric encryption and key exchange.
- How it works: it uses a public key for encryption and a private key for decryption, based on modular exponentiation and large prime numbers.
- Strength: strong for key exchange and digital signatures, but not for encrypting large messages directly.
- In this project: supports key generation and RSA cipher/decrypt operations.

## 4. PGP (XOR and AES)

- Purpose: hybrid encryption.
- How it works: the message is encrypted with a symmetric cipher (XOR or AES), and the symmetric key is then encrypted with RSA.
- Strength: combines the speed of symmetric encryption with the key-management benefits of RSA.
- In this project: PGP-XOR and PGP-AES are implemented as a wrapped-key format with `SYMMETRIC_KEY:RSA_KEY`.

## 5. Paillier

- Purpose: additively homomorphic encryption.
- How it works: ciphertexts can be combined in a way that preserves addition under the encryption, which is useful for privacy-preserving arithmetic.
- Strength: useful for secure computations without revealing plaintext values.
- In this project: supports key generation and Paillier encrypt/decrypt operations.

## Quick summary

- XOR: simple, weak, fast.
- AES: strong, modern block cipher.
- RSA: strong asymmetric crypto.
- PGP: RSA + symmetric encryption for practical message protection.
- Paillier: encryption designed for arithmetic on encrypted values.
