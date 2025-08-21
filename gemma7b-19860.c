//Gemma-7B DATASET v1.0 Category: File Encyptor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY_LENGTH 16
#define BUFFER_SIZE 512

typedef struct enigma_box {
    char key[KEY_LENGTH];
    int (*encrypt)(char *);
    int (*decrypt)(char *);
} enigma_box;

int enigma_encrypt(char *message) {
    enigma_box box;
    box.key[0] = 'S';
    box.key[1] = 'c';
    box.key[2] = 'r';
    box.key[3] = 'e';
    box.key[4] = 't';
    box.key[5] = 'a';
    box.key[6] = 'c';
    box.key[7] = 'i';
    box.key[8] = 'o';
    box.key[9] = 'n';
    box.key[10] = 'a';
    box.key[11] = 'l';
    box.key[12] = 'o';
    box.key[13] = 'w';
    box.key[14] = 'a';
    box.key[15] = 'y';

    int i = 0;
    for (i = 0; message[i] != '\0'; i++) {
        message[i] ^= box.key[i % KEY_LENGTH];
    }

    return 0;
}

int enigma_decrypt(char *message) {
    enigma_box box;
    box.key[0] = 'S';
    box.key[1] = 'c';
    box.key[2] = 'r';
    box.key[3] = 'e';
    box.key[4] = 't';
    box.key[5] = 'a';
    box.key[6] = 'c';
    box.key[7] = 'i';
    box.key[8] = 'o';
    box.key[9] = 'n';
    box.key[10] = 'a';
    box.key[11] = 'l';
    box.key[12] = 'o';
    box.key[13] = 'w';
    box.key[14] = 'a';
    box.key[15] = 'y';

    int i = 0;
    for (i = 0; message[i] != '\0'; i++) {
        message[i] ^= box.key[i % KEY_LENGTH];
    }

    return 0;
}

int main() {
    char message[] = "Hello, world!";

    enigma_encrypt(message);
    printf("%s", message);

    enigma_decrypt(message);
    printf("%s", message);

    return 0;
}