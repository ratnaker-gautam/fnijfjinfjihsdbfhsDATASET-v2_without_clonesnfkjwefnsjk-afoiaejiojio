//Falcon-180B DATASET v1.0 Category: Encryption ; Style: complex
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

void encrypt(char* input, char* key, char* output) {
    int i, j, k;
    int input_length = strlen(input);
    int key_length = strlen(key);

    if (input_length == 0 || key_length == 0) {
        printf("Error: Input and key cannot be empty.\n");
        exit(1);
    }

    if (input_length > MAX_SIZE) {
        printf("Error: Input is too long.\n");
        exit(1);
    }

    int output_length = input_length + 1;
    output[output_length - 1] = '\0';

    for (i = 0; i < input_length; i++) {
        output[i] = input[i];
    }

    for (i = 0, j = 0; i < input_length; i++) {
        if (isalpha(input[i])) {
            if (isupper(input[i])) {
                output[i] = 'A' + (key[j] - 'A') % 26;
            } else {
                output[i] = 'a' + (key[j] - 'a') % 26;
            }
            j = (j + 1) % key_length;
        }
    }
}

int main() {
    char input[MAX_SIZE];
    char key[MAX_SIZE];
    char output[MAX_SIZE];

    printf("Enter the input string: ");
    fgets(input, MAX_SIZE, stdin);

    printf("Enter the encryption key: ");
    fgets(key, MAX_SIZE, stdin);

    encrypt(input, key, output);

    printf("Encrypted string: %s\n", output);

    return 0;
}