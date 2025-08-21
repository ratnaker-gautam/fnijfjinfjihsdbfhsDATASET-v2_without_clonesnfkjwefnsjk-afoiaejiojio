//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: Claude Shannon
// Claude Shannon's Arithmetic Cipher

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to encode a message using Shannon's Arithmetic Cipher
char *encode(char *message, float key) {
    int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
    char *encoded_message;
    float fraction, sum, product;

    // Initialize variables
    i = 0;
    j = 0;
    k = 0;
    l = 0;
    m = 0;
    n = 0;
    o = 0;
    p = 0;
    q = 0;
    r = 0;
    s = 0;
    t = 0;
    u = 0;
    v = 0;
    w = 0;
    x = 0;
    y = 0;
    z = 0;
    encoded_message = malloc(strlen(message) * sizeof(char));

    // Loop through each character in the message
    while (message[i] != '\0') {
        // Convert the character to an integer
        j = message[i] - 'a';

        // Calculate the fraction of the character's position in the alphabet
        fraction = (float)j / 26;

        // Calculate the sum of the fractions of all the characters in the message
        sum = 0;
        for (k = 0; k < i; k++) {
            l = message[k] - 'a';
            sum += (float)l / 26;
        }

        // Calculate the product of the key and the sum
        product = key * sum;

        // Convert the product to an integer
        m = (int)product;

        // Calculate the difference between the product and the integer
        n = product - m;

        // Convert the fraction to a string
        o = (int)(fraction * 10000);
        p = sprintf(encoded_message + j, "%04d", o);

        // Convert the difference to a string
        q = (int)(n * 10000);
        r = sprintf(encoded_message + j, "%04d", q);

        // Increment the index of the character
        i++;
    }

    // Return the encoded message
    return encoded_message;
}

// Function to decode a message using Shannon's Arithmetic Cipher
char *decode(char *encoded_message, float key) {
    int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
    char *decoded_message;
    float fraction, sum, product;

    // Initialize variables
    i = 0;
    j = 0;
    k = 0;
    l = 0;
    m = 0;
    n = 0;
    o = 0;
    p = 0;
    q = 0;
    r = 0;
    s = 0;
    t = 0;
    u = 0;
    v = 0;
    w = 0;
    x = 0;
    y = 0;
    z = 0;
    decoded_message = malloc(strlen(encoded_message) * sizeof(char));

    // Loop through each character in the encoded message
    while (encoded_message[i] != '\0') {
        // Convert the first four characters of the encoded message to an integer
        j = atoi(encoded_message + i);

        // Convert the next four characters of the encoded message to an integer
        k = atoi(encoded_message + i + 4);

        // Calculate the fraction of the character's position in the alphabet
        fraction = (float)j / 10000;

        // Calculate the sum of the fractions of all the characters in the encoded message
        sum = 0;
        for (l = 0; l < i; l++) {
            m = atoi(encoded_message + l);
            sum += (float)m / 10000;
        }

        // Calculate the product of the inverse of the key and the sum
        product = (1 / key) * sum;

        // Convert the product to an integer
        n = (int)product;

        // Calculate the difference between the product and the integer
        o = product - n;

        // Convert the fraction to a character
        p = (char)((fraction - o) * 26);

        // Add the character to the decoded message
        decoded_message[k] = p;

        // Increment the index of the character
        i += 8;
    }

    // Return the decoded message
    return decoded_message;
}

// Function to test the Shannon Arithmetic Cipher
int main() {
    char *message = "Hello, world!";
    float key = 0.5;
    char *encoded_message = encode(message, key);
    char *decoded_message = decode(encoded_message, key);

    printf("Original message: %s\n", message);
    printf("Encoded message: %s\n", encoded_message);
    printf("Decoded message: %s\n", decoded_message);

    return 0;
}