# Vigenère Cipher with Row & Column Permutations

A C++ console program that encrypts and decrypts text using the classic Vigenère cipher, with optional column and row permutation rounds layered on top for extra diffusion.

Built for a cryptography assignment at Notre Dame University – Louaize (NDU), Lebanon.

## Features
- **Vigenère substitution:** shifts each letter using a keyword, and leaves spaces and punctuation unchanged
- **Column permutation:** writes the text into a grid and reads the columns in an order set by a keyword
- **Row permutation:** reorders the rows of the grid using a second keyword
- **Full decryption:** reverses every round in the opposite order to recover the original text
- Interactive menu to encrypt, decrypt, or exit

## How to run
You need a C++17 compiler (g++, clang, or Visual Studio).

```bash
g++ -std=c++17 vigenere_cipher.cpp -o vigenere
./vigenere
```

On Windows with Visual Studio, open `vigenere_cipher.cpp`, then build and run.

## Example
| Step | Key | Result |
|---|---|---|
| Plaintext | | `joseph` |
| Vigenère | `orange` | `xfsrvl` |
| Column permutation | `george` | `flxvsr` |
| Row permutation | `elie` | `fl__srxv` |

Decrypting `fl__srxv` with the same keys in reverse order gives back `joseph`.

![Program output](assets/output.png)

## How it works
1. **Substitution:** each letter is shifted forward by the matching letter of the key (`a` = 0, `b` = 1, …), and the key repeats as needed.
2. **Key ordering:** `getKeyOrder()` sorts the letters of a permutation keyword alphabetically to decide the order in which columns or rows are read.
3. **Padding:** empty grid cells are filled with `_` so the grid stays rectangular. The padding is removed after decryption.
4. **Reversibility:** decryption undoes the row permutation, then the column permutation, then the Vigenère shift.

## Limitations
This is an educational project. The Vigenère cipher is broken by frequency analysis and the Kasiski examination, and the permutation rounds add complexity but not modern-level security. Real systems should use standard algorithms like AES.

## Author
Joseph Yammine – Computer Science student, Notre Dame University – Louaize (NDU), Lebanon
