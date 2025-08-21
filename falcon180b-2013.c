//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 16
#define MAX_FILE_SIZE 1000000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    FILE *file;
} FileEncryptor;

void generate_key(char *key, int key_length) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    for (int i = 0; i < key_length; i++) {
        key[i] = charset[rand() % (sizeof(charset) - 1)];
    }
    key[key_length] = '\0';
}

void encrypt_file(FILE *file, char *key) {
    char buffer[MAX_FILE_SIZE];
    int buffer_length = 0;
    int key_index = 0;

    while (fgets(buffer + buffer_length, MAX_FILE_SIZE - buffer_length, file)!= NULL) {
        int buffer_size = strlen(buffer);
        for (int i = 0; i < buffer_size; i++) {
            char c = toupper(buffer[i]);
            if (isalpha(c)) {
                buffer[i] = (char) (((int) c + (int) key[key_index]) % 26 + 'A');
            } else {
                buffer[i] = c;
            }
            key_index++;
            if (key_index >= strlen(key)) {
                key_index = 0;
            }
        }
        buffer_length += buffer_size;
    }

    rewind(file);
    fseek(file, 0, SEEK_SET);
    ftruncate(fileno(file), 0);

    fprintf(file, "%s", buffer);
}

int main() {
    FILE *file = fopen("example.txt", "r+");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char key[MAX_KEY_LENGTH];
    generate_key(key, MAX_KEY_LENGTH);

    FileEncryptor encryptor = {
       .key = key,
       .key_length = strlen(key),
       .file = file
    };

    encrypt_file(encryptor.file, encryptor.key);

    fclose(file);
    return 0;
}