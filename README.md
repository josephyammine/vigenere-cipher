# Vigenere Cipher with Multi-Round Permutations

For this assignment, I built a C++ program that encrypts and decrypts messages using the classic Vigenere cipher along with extra row and column permutation rounds for added security.

# How to Run
1. first i open my `vigenere_cipher.cpp` file in visual studio.
2. i then built and ran the program
3. i added and then used the interactive console menu to choose between encryption or decryption or exiting the program and i made the user choose from the numbers 1, 2 and 3, based on if they want to encrypt, decrypt, or exit the program respectively.

When i choose the number 1 to encrypt, the program that i designed asks me for the plain text first, which i will use my real name "joseph" as an example, then the program asks for the key that i want to use which i choose the word "orange" as an example key. I get the word " xfsrvl ". I then coded the program to ask if i want to applly a column permutation first, by choosing y or n as yes or no, in this example i say yes, then i insert the column permutation key "george" (my brothers name as an example). I then get the word "flxvsr_" after the column permutation.

The same process applies to the row permutation, i type y as in yes to row permutate it, i choose the key "elie" (my dads name as an example) until i get the final cipher textwhich is "fl__srxv", and after that, the option to encrypt again, decrypt, or exit the program.

im going to decrypt it again while working my way backwards:

# How My Logic Works
* **Vigenere Substitution:** The program shifts letters based on the secret keyword while leaving spaces and punctuation untouched.
* **Row & Column Transpositions:** After substitution, the text gets mapped onto a grid. I wrote a helper function (`getKeyOrder`) that sorts the permutation keyword alphabetically to figure out the exact read and write order for the rows and columns.
* **Reversibility:** When decrypting, the program runs the transposition and substitution steps in reverse order so the final text matches the original plaintext.