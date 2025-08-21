//MISTRAL-7B DATASET v1.0 Category: Encryption ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define KEY_LENGTH 16
#define MAX_INPUT_LENGTH 100

void quadratic_substitution(int *key, int *plaintext, int *ciphertext, int length) {
    for (int i = 0; i < length; i++) {
        int quadratic = pow(plaintext[i], 2);
        for (int j = 0; j < KEY_LENGTH; j++) {
            quadratic = (quadratic * key[j] + i + 1) % 26;
        }
        ciphertext[i] = quadratic + 'A';
    }
}

int main() {
    char cleartext[MAX_INPUT_LENGTH];
    char key[KEY_LENGTH];
    int ciphertext_length = 0;
    int plaintext[MAX_INPUT_LENGTH];
    int ciphertext[MAX_INPUT_LENGTH];

    printf("Enter clear text: ");
    fgets(cleartext, MAX_INPUT_LENGTH, stdin);
    cleartext[strcspn(cleartext, "\n")] = '\0';

    printf("Enter key (16 characters): ");
    fgets(key, KEY_LENGTH, stdin);
    key[strcspn(key, "\n")] = '\0';

    int text_length = strlen(cleartext);

    for (int i = 0; i < text_length; i++) {
        plaintext[i] = cleartext[i] - 'A';
        ciphertext_length += 1;
    }

    quadratic_substitution((int *)key, plaintext, ciphertext, text_length);

    printf("\nEncrypted text:\n");
    for (int i = 0; i < text_length; i++) {
        printf("%c", ciphertext[i] + 'A');
    }
    printf("\n");

    return 0;
}