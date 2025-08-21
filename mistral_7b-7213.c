//MISTRAL-7B DATASET v1.0 Category: Modern Encryption ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct {
    int length;
    char data[1];
} string;

// Encryption function with a twist of randomness
void encrypt(string* str) {
    srand(time(NULL));
    int i, key = rand() % 26;

    for (i = 0; i < str->length; i++) {
        if (isalpha(str->data[i])) {
            if (isupper(str->data[i]))
                str->data[i] = (char) (((int)str->data[i] - 65 + key) % 26 + 65);
            else
                str->data[i] = (char) (((int)str->data[i] - 97 + key) % 26 + 97);
        }
    }
}

// Decryption function with a twist of reversed randomness
void decrypt(string* str) {
    srand(time(NULL));
    int i, key = -(rand() % 26);

    for (i = 0; i < str->length; i++) {
        if (isalpha(str->data[i])) {
            if (isupper(str->data[i]))
                str->data[i] = (char) (((int)str->data[i] - key - 65) % 26 + 65);
            else
                str->data[i] = (char) (((int)str->data[i] - key - 97) % 26 + 97);
        }
    }
}

// Function to print string in reverse order
void print_reverse(string* str) {
    int i;
    for (i = str->length - 1; i >= 0; i--)
        putchar(str->data[i]);
    putchar('\n');
}

// Function to allocate memory for a new string and copy data
string* copy_string(const char* src) {
    int len = strlen(src) + 1;
    string* str = malloc(sizeof(string) + len);
    str->length = len;
    strcpy(str->data, src);
    return str;
}

int main() {
    string* message = copy_string("This is a secret message.");
    string* encrypted = (string*)calloc(1, sizeof(string));
    string* decrypted = (string*)calloc(1, sizeof(string));

    encrypt(message);
    print_reverse(message); // Print original message in reverse order before encryption

    strcpy(encrypted->data, "Encrypted message: ");
    strcat(encrypted->data, message->data);
    print_reverse(encrypted); // Print encrypted message in reverse order

    decrypt(message);
    strcpy(decrypted->data, "Decrypted message: ");
    strcat(decrypted->data, message->data);
    print_reverse(decrypted); // Print decrypted message in reverse order

    free(message);
    free(encrypted);
    free(decrypted);

    return 0;
}