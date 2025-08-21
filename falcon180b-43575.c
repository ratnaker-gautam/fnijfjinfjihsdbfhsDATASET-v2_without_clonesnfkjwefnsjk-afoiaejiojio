//Falcon-180B DATASET v1.0 Category: Encryption ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY "mysecretkey"
#define BLOCK_SIZE 16

void encrypt(char *input, char *output) {
    int i, j, n, m;
    char temp[BLOCK_SIZE + 1] = "";

    for (i = 0; i < strlen(input); i += BLOCK_SIZE) {
        m = i;
        strncat(temp, input + i, BLOCK_SIZE);
        for (j = 0; j < BLOCK_SIZE; j++) {
            n = temp[j] + *(KEY + j % strlen(KEY));
            output[m + j] = n % 256;
        }
    }
}

void decrypt(char *input, char *output) {
    int i, j, n, m;
    char temp[BLOCK_SIZE + 1] = "";

    for (i = 0; i < strlen(input); i += BLOCK_SIZE) {
        m = i;
        strncat(temp, input + i, BLOCK_SIZE);
        for (j = 0; j < BLOCK_SIZE; j++) {
            n = *(KEY + j % strlen(KEY)) - temp[j] + 256;
            if (n < 0)
                n += 256;
            output[m + j] = n;
        }
    }
}

int main() {
    char input[1000], output[1000];
    int len;

    printf("Enter the string to encrypt: ");
    fgets(input, 1000, stdin);

    len = strlen(input);
    if (len % BLOCK_SIZE!= 0) {
        printf("Error: Input string length is not a multiple of block size.\n");
        return 1;
    }

    encrypt(input, output);

    printf("Encrypted string: %s\n", output);

    return 0;
}