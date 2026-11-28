# MyPGP

A small command-line crypto toolbox written in C++20. It can encrypt and decrypt messages, and generate keys, with these algorithms:

| Crypto system | Type | Cipher / decipher | Key generation | Block mode (`-b`) |
|---|---|:-:|:-:|:-:|
| `xor`      | Symmetric                  | ✅ | — | ✅ |
| `aes`      | Symmetric (128/192/256-bit) | ✅ | — | ✅ |
| `rsa`      | Asymmetric                 | ✅ | ✅ | — |
| `pgp-xor`  | Hybrid: RSA + XOR          | ✅ | — | ✅ |
| `pgp-aes`  | Hybrid: RSA + AES          | ✅ | — | ✅ |
| `paillier` | Asymmetric, homomorphic    | ✅ | ✅ | — |

For a short explanation of how each algorithm works, see [docs/ALGORITHMS.md](docs/ALGORITHMS.md).

---

## Table of contents

- [Requirements](#requirements)
- [Build](#build)
- [Usage](#usage)
- [Data formats](#data-formats)
- [Examples](#examples)
- [Exit codes](#exit-codes)
- [Project structure](#project-structure)
- [Authors](#authors)

---

## Requirements

- `clang++` with C++20 support
- `make`
- [GMP](https://gmplib.org/) with its C++ bindings (`gmpxx`), used for big-number arithmetic in RSA and Paillier

On Debian/Ubuntu:

```sh
sudo apt install clang make libgmp-dev
```

## Build

```sh
make        # builds ./my_pgp
make clean  # removes object files
make fclean # removes object files and the binary
make re     # full rebuild
```

## Usage

```
./my_pgp CRYPTO_SYSTEM MODE [OPTIONS] [key]
```

The **message is read from standard input**, and the result is printed to standard output.

| Argument | Description |
|---|---|
| `CRYPTO_SYSTEM` | `xor`, `aes`, `rsa`, `pgp-xor`, `pgp-aes` or `paillier` |
| `-c` | Cipher: the message is clear text and gets encrypted |
| `-d` | Decipher: the message is encrypted and gets decrypted |
| `-g P Q` | Generate a key pair from the primes `P` and `Q` (`rsa` and `paillier` only). No message is read. |
| `-b` | Block mode (`xor`, `aes`, `pgp-*`): process a single block. The message and the symmetric key must be the same size. Can be placed anywhere after `MODE`. |
| `key` | The key used to cipher or decipher (not used with `-g`) |

Run `./my_pgp -h` to print the built-in help.

## Data formats

- **Numbers and keys are hexadecimal, in little-endian byte order**, and must have an even number of digits (e.g. `0101` is the number 257, and `010001` is 65537).
- **Ciphertext** is printed as hexadecimal. When deciphering, pass that hexadecimal back on stdin.
- **Symmetric keys** (`xor`, `aes`): a hexadecimal string. AES keys must be 16, 24 or 32 bytes (32, 48 or 64 hex digits).
- **RSA and Paillier keys**: `EXPONENT-MODULUS`, as printed by `-g`.
- **PGP keys**: `SYMMETRIC_KEY:RSA_KEY`.
  - To **cipher**, use the clear symmetric key and the RSA **public** key.
  - To **decipher**, use the *encrypted* symmetric key (the first line printed when ciphering) and the RSA **private** key.

## Examples

### XOR

```sh
$ printf 'hello' | ./my_pgp xor -c 6b6579
0409150e0d
$ printf 'hello' | ./my_pgp xor -c 6b6579 | ./my_pgp xor -d 6b6579
hello
```

### AES

```sh
$ printf 'All You Need Is Love' | ./my_pgp aes -c 000102030405060708090a0b0c0d0e0f
942c5b85d5e14eeefaa609a1219b3df5411aaf59cd88318b2dc9f7abe6a1e393
$ printf '942c5b85d5e14eeefaa609a1219b3df5411aaf59cd88318b2dc9f7abe6a1e393' \
    | ./my_pgp aes -d 000102030405060708090a0b0c0d0e0f
All You Need Is Love
```

Single block (the message must be exactly as long as the key):

```sh
$ printf 'Sixteen byte msg' | ./my_pgp aes -c -b 000102030405060708090a0b0c0d0e0f
d0e7b22a839ff236badd8a31baf24a2d
```

### RSA

Generate a key pair from two primes (here `d3` = 211 and `e3` = 227), then encrypt and decrypt:

```sh
$ ./my_pgp rsa -g d3 e3
public key: 0101-19bb
private key: 9d5b-19bb
$ printf '2a' | ./my_pgp rsa -c 0101-19bb
eb36
$ printf 'eb36' | ./my_pgp rsa -d 9d5b-19bb
2a
```

> The message must be smaller than the modulus. Use large primes for real data.

### Paillier

```sh
$ ./my_pgp paillier -g d3 e3
public key: 1abb-19bb
private key: b25c-19bb
$ printf '2a' | ./my_pgp paillier -c 1abb-19bb
6f006763
$ printf '6f006763' | ./my_pgp paillier -d b25c-19bb
2a
```

Paillier encryption is randomized, so the ciphertext changes on every run.

### PGP (hybrid RSA + XOR / AES)

PGP needs an RSA modulus larger than the symmetric key, so first generate a key pair from big primes:

```sh
P=4b1da73924978f2e9c1f04170e46820d648edbee12ccf4d4462af89b080c86e1
Q=bb3ca1e126f7c8751bd81bc8daa226494efb3d128f72ed9f6cacbe96e14166cb
./my_pgp rsa -g $P $Q
# public key: 010001-c9f91a9f...
# private key: 81b08f4e...-c9f91a9f...
```

Ciphering prints **two lines**: the RSA-encrypted symmetric key, then the encrypted message.

```sh
$ printf 'Secret message' | ./my_pgp pgp-aes -c 000102030405060708090a0b0c0d0e0f:$PUBLIC_KEY
a81206361c88f66a...   # encrypted symmetric key
ebc3f8086a757997939a68ec1d3107b5   # encrypted message
```

To decipher, give the encrypted message on stdin and `ENCRYPTED_SYMMETRIC_KEY:PRIVATE_KEY` as the key:

```sh
$ printf 'ebc3f8086a757997939a68ec1d3107b5' \
    | ./my_pgp pgp-aes -d $ENCRYPTED_KEY:$PRIVATE_KEY
Secret message
```

`pgp-xor` works the same way, with XOR as the symmetric cipher.

## Exit codes

| Code | Meaning |
|---|---|
| `0`  | Success |
| `84` | Invalid arguments or an error during processing (details are printed on stderr) |

```sh
$ ./my_pgp aes -c 00
Invalid arguments: AES key must be 128, 192 or 256 bits long
```

## Project structure

```
.
├── Makefile
├── docs/
│   └── ALGORITHMS.md        # how each algorithm works
├── include/                 # headers, one folder per algorithm
│   ├── Utils.hpp            # argument parsing, hex helpers, I/O
│   ├── XOR/  AES/  RSA/  PGP/  PAILLIER/
└── src/
    ├── main.cpp             # parses arguments and dispatches to an algorithm
    ├── Utils/               # parsing.cpp, utils.cpp
    └── Algorithm/
        ├── XOR/
        ├── AES/             # key schedule, cipher and decipher
        ├── RSA/             # key generation, cipher and decipher
        ├── PGP/             # RSA + XOR / AES hybrid
        └── PAILLIER/        # key generation, cipher and decipher
```

## Disclaimer

This is an educational project (Epitech). It has not been audited and should not be used to protect real data.

## Authors

- Robin Wipff — robin.wipff@epitech.eu
- Gabriel Witkiewicz — gabriel.witkiewicz@epitech.eu
