#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TEXT 1024




/*
    Helper function for generate_prime. 
    Checks whether a number is prime. 
*/
bool isPrime(long long number) {

    if (number < 2) {
        return false;
    }
    for (long long i = 2; i * i <= number; i++) {
        if (number % i == 0) {
            return false;
        }
    }

    return true;
}

/*
    Helper Function to choose Values P and Q. 
    Generates a random prime number between 100 and 999.

*/
long long generate_prime() {

    long long number = 100 + rand() % 900;

    while (!isPrime(number)) {
        number = 100 + rand() % 900;
    }

    return number;
}



/*
    Euclidean Algorithm.

    Helper Function to calculate the GCD of two numbers
    Used for the creation of the public key. 
*/
long long findGCD(long long a, long long b) {

    while (b != 0) {
        long long temp = b;
        b = a % b;
        a = temp;
    }

    return a;
}

/*
    Finds possible exponent value e that satisfies the following conditons:

        1. 1 < e < euler_phi(n)
        2. e is a co-prime value of euler_phi(n) 
                - Meaning, the GCD of e, and euler_phi(n) is 1
*/
long long generate_public(long long phi_n) {

    //e cannot equal 2, as both generated prime numbers are odd, but n = P*Q will always be even, so 2 is not a possible option
    long long e = 3; // e must be greater than 1 and coprime with phi_n

    while (e < phi_n) {

        if (findGCD(e, phi_n) == 1) {
            return e;
        }
        e++;
    }

    return -1;
}


/*
    Using the generated value e, and phi_n, calculate the 
    private key d such that (d * e) % phi_n == 1

*/
long long generate_private(long long e, long long phi_n) {

    long long d = 1;

    while (d < phi_n) {

        if ((d * e) % phi_n == 1) {
            return d;
        }
        d++;
    }

    return -1;
}





/*
    Modular Square-and-Multiply Method.

    Calculates (base ^ exponent) % n without calculating the entire power.
    We have to do this, as due to the large numbers p, q, and their subsequent calculations of n, phi(n),
    there is a possiblity of having integer overflow, which miscalculates encryption/decryption.

    This is possible due to the following formula for Modular arithmetic:
    (a * b) mod n = ((a mod n) * (b mod n)) mod n

*/
long long squareAndMultiply(long long base, long long exponent, long long n) {

    long long result = 1;
    base = base % n;

    while (exponent > 0) {

        if (exponent % 2 == 1) {
            result = (result * base) % n;
        }

        base = (base * base) % n;
        exponent = exponent / 2;
    }

    return result;
}


/*
    Encrypts a numerical value using the public key.
    Cipher_text = plain_text^e mod n
*/
long long RSA_Encrypt(long long n, long long public_key, long long plain_text) {
    return squareAndMultiply(plain_text, public_key, n);
}
/*
    Decrypts a numerical value using the private key.
    plain_text = Cipher_text^d mod n
*/
long long RSA_Decrypt(long long n, long long private_key, long long cipher_text) {
    return squareAndMultiply(cipher_text, private_key, n);
}




/*
    Encrypts each character of the message.

    The reason we can encrypt characters is because each character is assigned an ASCII value. C automatically knows that,
    so if the first character wihtin the plain_text[] array is 'A', then C assigns the decimal value of 65 to it, and we can
    encrypt that number easily. For each character within the array, we can seperately call the encryption function. 
*/
void encrypt_text(long long n, long long public_key,char plain_text[], long long encrypted_text[]) {

    for (int i = 0; plain_text[i] != '\0'; i++) {
        encrypted_text[i] = RSA_Encrypt(n, public_key,(unsigned char)plain_text[i]);
    }
}

/*
Decrypts each encrypted value back into a character.
*/
void decrypt_text(long long n, long long private_key,long long encrypted_text[], char decrypted_text[],int length) {
    for (int i = 0; i < length; i++) {
        decrypted_text[i] = (char)RSA_Decrypt(n, private_key,encrypted_text[i]);
    }

    decrypted_text[length] = '\0'; // \0 means it is the end of the array. 
}




int main() {
    srand((unsigned int)time(NULL)); //This is for Pseudo-Random. We are changing the Randomization seed based on system time

    //          GENERAL CALCULATIONS            

    //State or Generate Prime numbers (n = p*q MUST BE GREATER THAN 255)
    long long p = generate_prime();
    long long q = generate_prime();

    while (p == q) { //Safety case if p = q
        q = generate_prime();
    }

    //Calculate n, phi(n)
    long long n = p * q;
    long long phi_n = (p - 1) * (q - 1);

    //Generate public and private keys
    long long public_key = generate_public(phi_n);
    long long private_key = generate_private(public_key, phi_n);

    if (public_key == -1 || private_key == -1) {
        printf("Key generation failed.\n");
        return 1;
    }


    //          DISPLAY CHOSEN AND CALCULATED VALUES            

    //Message arrays, mainly just used to easily show the decryption of each character within a message.
    char plain_text[MAX_TEXT];          //MAX_TEXT  = 1024 by default, but can be changed
    long long encrypted_text[MAX_TEXT];
    char decrypted_text[MAX_TEXT];

    //Show chosen/calculated values
    printf("p: %lld\n", p);
    printf("q: %lld\n", q);
    printf("n: %lld\n", n);
    printf("phi_n: %lld\n", phi_n);

    printf("Public Key (e, n): (%lld, %lld)\n", public_key, n);
    printf("Private Key (d, n): (%lld, %lld)\n", private_key, n);



    //          USER INPUT AND RESULTS            
-
    // Message input, If the user enters an empty message, return
    printf("\nEnter your message: ");
    if (fgets(plain_text, MAX_TEXT, stdin) == NULL) { //allows inputs of size MAX_TEXT using the Standard Input(Stdin) and puts into the plain_text array
        printf("Failed to read message.\n");-
        return 1;
    }

    plain_text[strcspn(plain_text, "\n")] = '\0'; //Removes the /newline char in array, and replaces with \0 to signal the end of message 
    int length = strlen(plain_text); //Length of message
    if (length == 0) {
        printf("Message cannot be empty.\n");
        return 1;
    }

    // Encrypt and decrypt the message
    encrypt_text(n, public_key, plain_text, encrypted_text);
    decrypt_text(n, private_key, encrypted_text,decrypted_text, length);

    //Results
    printf("\nPlain Text: %s\n", plain_text);
    printf("Encrypted Message: ");

    for (int i = 0; i < length; i++) {
        printf("%lld ", encrypted_text[i]);
    }

    printf("\n");
    printf("\nDecrypted Message: %s\n", decrypted_text);
    if (strcmp(plain_text, decrypted_text) == 0) {
        printf("\nVerification: Successful\n");
    } else {
        printf("\nVerification: Failed\n");
    }

    return 0;
}

//SAMPLE INPUT FOR ALL FORMS
//RSA Encryption Text: aAbBcCdDeEfFgGhHiIjJkKlLmMnNoOpPqQrRsStTuUvVwWxXyYzZ 1234567890 !@#$%^&*()-_=+[{]}\|;:'",<.>/? 
//Get-Content tests.txt | ForEach-Object { $_ | .\rsa.exe } > results.txt (For Powershell Automatic Testing)