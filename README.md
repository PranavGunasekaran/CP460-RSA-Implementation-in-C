# CP460-RSA-Implementation-in-C

## Project Description

This project implements the RSA encryption and decryption algorithm from scratch using C, without external cryptography libraries. The program generates public and private keys, accepts a text message, encrypts each character, and decrypts the ciphertext back into the original message. It also verifies whether the decrypted message matches the original input.

The purpose of this project is to demonstrate the mathematical operations behind RSA rather than provide a secure implementation for real-world use.

## Implementation

### Key Generation

- Two distinct prime numbers, `p` and `q`, are randomly generated between 100 and 999. The pseudorandom number generator is seeded using the current system time.
- The modulus is calculated using `n = p * q`.
- Euler's totient is calculated using `phi_n = (p - 1) * (q - 1)`.
- The public exponent `e` is selected starting from 3, using the Euclidean algorithm to ensure `GCD(e, phi_n) = 1`.
- The private exponent `d` is calculated by searching for a value that satisfies `(d * e) % phi_n == 1`.
- The public key is `(e, n)` and the private key is `(d, n)`.

### Encryption and Decryption

Each character is treated as an unsigned byte. On an ASCII-compatible system, for example, the letter `A` has a numerical value of 65. Encrypting characters separately ensures that each plaintext value is smaller than the modulus.

Encryption: `C = M^e mod n`

Decryption: `M = C^d mod n`

The encrypted numerical values are stored in a `long long` array. After decryption, the values are converted back into characters and compared with the original message using `strcmp()`.

### Modular Square-and-Multiply

Direct exponentiation can produce values larger than the capacity of a 64-bit integer. To avoid calculating the entire power, the program uses the modular square-and-multiply method.

The function checks the rightmost binary digit of the exponent using `% 2`. If the digit is 1, it multiplies the result by the base. The base is squared in every iteration, and the exponent is divided by 2 to move to the next binary digit.

Applying the modulus throughout the calculation is possible because:

```text
(a * b) mod n = ((a mod n) * (b mod n)) mod n
```

This keeps intermediate values within a safe range for the selected prime sizes and reduces the number of iterations to logarithmic time with respect to the exponent.

## Main Functions

- `isPrime()` - Checks whether a number is prime.
- `generate_prime()` - Generates a random three-digit prime number.
- `findGCD()` - Calculates the GCD using the Euclidean algorithm.
- `generate_public()` - Finds a valid public exponent.
- `generate_private()` - Finds the modular multiplicative inverse of the public exponent.
- `squareAndMultiply()` - Performs modular exponentiation.
- `RSA_Encrypt()` and `RSA_Decrypt()` - Encrypt and decrypt individual numerical values.
- `encrypt_text()` and `decrypt_text()` - Process the characters of a message.

## Compilation and Execution

Requirements: GCC and a terminal. The following commands are intended for Windows PowerShell in VS Code.

Compile the program:

```powershell
gcc rsa.c -o rsa.exe
```

Run the program:

```powershell
.\rsa.exe
```

Enter a message when prompted. The program displays the generated keys, original message, encrypted numerical values, decrypted message, and verification result.

## Testing and Verification

A regular text file named `tests.txt` can be used to store test cases, with one message per line. Run all test cases using:

```powershell
Get-Content tests.txt | ForEach-Object { $_ | .\rsa.exe }
```

To save the output to a text file:

```powershell
Get-Content tests.txt | ForEach-Object { $_ | .\rsa.exe } > results.txt
```

Recommended test cases:

- Normal text: `Hello, This is RSA for CP460`
- Uppercase and lowercase letters
- Numbers and special characters
- Repeated characters
- A single character
- Multiple spaces and whitespace-only input
- Empty input (a blank line)
- Maximum-length input (1023 characters)
- The same message with different generated keys

Valid messages should produce `Verification: Successful`. Empty input should be rejected if the empty-message check is included after newline removal. Test results should be checked in `results.txt`; the command does not automatically count passed or failed cases.

## Limitations

- The program uses small prime numbers for demonstration purposes.
- The pseudorandom number generator is not cryptographically secure. Executions within the same second may generate identical keys.
- Characters are encrypted individually without padding, so repeated characters produce identical ciphertext under the same key.
- Private key information is displayed for demonstration purposes only.