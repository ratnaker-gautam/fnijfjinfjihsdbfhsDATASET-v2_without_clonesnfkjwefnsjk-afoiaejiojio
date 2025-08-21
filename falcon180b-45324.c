//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define KEY_SIZE 16
#define BLOCK_SIZE 16

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point top_left;
    Point bottom_right;
} Rectangle;

typedef struct {
    int width;
    int height;
} Size;

typedef struct {
    char* filename;
    char* mode;
} File;

void generate_key(char* key, int key_size) {
    srand(time(NULL));
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_size] = '\0';
}

void encrypt_file(File* file, char* key) {
    FILE* fp = fopen(file->filename, file->mode);
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", file->filename);
        exit(1);
    }

    char buffer[BLOCK_SIZE];
    int bytes_read;

    while ((bytes_read = fread(buffer, 1, BLOCK_SIZE, fp)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            char c = buffer[i];
            if (isalpha(c)) {
                int index = tolower(c) - 'a';
                c = (index + key[index % KEY_SIZE]) % 26 + 'a';
            }
            fwrite(&c, 1, 1, stdout);
        }
    }

    fclose(fp);
}

int main(int argc, char* argv[]) {
    if (argc!= 4) {
        printf("Usage: %s <filename> <mode> <key>\n", argv[0]);
        exit(1);
    }

    File file;
    file.filename = argv[1];
    file.mode = argv[2];

    char key[KEY_SIZE + 1];
    generate_key(key, KEY_SIZE);

    encrypt_file(&file, key);

    return 0;
}