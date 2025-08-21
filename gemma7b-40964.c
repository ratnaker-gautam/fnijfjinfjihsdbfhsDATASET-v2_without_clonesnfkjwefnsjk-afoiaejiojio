//Gemma-7B DATASET v1.0 Category: File Encyptor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 1024

typedef struct Key {
    char key[MAX_KEY_SIZE];
    int key_size;
} Key;

Key generate_key(int key_size) {
    Key key;
    key.key_size = key_size;

    for (int i = 0; i < key_size; i++) {
        key.key[i] = rand() % 256;
    }

    return key;
}

int encrypt_file(Key key, char *file_name) {
    FILE *fp = fopen(file_name, "r");
    if (fp == NULL) {
        return -1;
    }

    char buffer[4096];
    int read_size = 0;

    while ((read_size = fread(buffer, 1, 4096, fp)) > 0) {
        for (int i = 0; i < read_size; i++) {
            buffer[i] ^= key.key[i % key.key_size];
        }

        fwrite(buffer, 1, read_size, fp);
    }

    fclose(fp);

    return 0;
}

int main() {
    Key key = generate_key(16);
    encrypt_file(key, "my_secret.txt");

    return 0;
}