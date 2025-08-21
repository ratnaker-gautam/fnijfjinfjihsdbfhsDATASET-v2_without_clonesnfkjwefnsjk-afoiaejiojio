//Gemma-7B DATASET v1.0 Category: File Encyptor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_KEY_LENGTH 1024

typedef struct Key {
    char key[MAX_KEY_LENGTH];
    int key_length;
} Key;

Key generate_key() {
    Key key;
    key.key_length = rand() % MAX_KEY_LENGTH + 1;
    for (int i = 0; i < key.key_length; i++) {
        key.key[i] = rand() % 256;
    }
    return key;
}

void encrypt_file(Key key, char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Error opening file");
        exit(1);
    }

    char *data = NULL;
    size_t data_size = 0;
    size_t read_size = 0;

    while ((read_size = fread(data, 1, data_size, fp)) > 0) {
        data_size += read_size;
        data = realloc(data, data_size);
        for (int i = 0; i < read_size; i++) {
            data[i] ^= key.key[i % key.key_length];
        }
    }

    fclose(fp);

    fp = fopen(filename, "w");
    if (!fp) {
        perror("Error writing file");
        exit(1);
    }

    fwrite(data, data_size, 1, fp);
    fclose(fp);
}

int main() {
    Key key = generate_key();
    encrypt_file(key, "myfile.txt");
    return 0;
}