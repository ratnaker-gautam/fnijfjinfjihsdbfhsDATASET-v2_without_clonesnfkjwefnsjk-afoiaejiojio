//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 16

struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
} options;

void generate_key(char *key, int length) {
    for (int i = 0; i < length; i++) {
        char c = rand() % 94 + 33; // ASCII printable characters (33-126)
        key[i] = c;
    }
    key[length] = '\0';
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <encrypt|decrypt> <filename>\n", argv[0]);
        return 1;
    }

    options.key_length = 0;
    generate_key(options.key, MAX_KEY_LENGTH);

    char *file_mode = argv[1];
    char *filename = argv[2];
    FILE *file = fopen(filename, "rb+");

    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return 1;
    }

    char *buffer = malloc(1024);
    int buffer_size = 0;

    if (file_mode[0] == 'e' || file_mode[0] == 'E') {
        while ((buffer_size = fread(buffer, 1, 1024, file)) > 0) {
            int i;
            for (i = 0; i < buffer_size; i++) {
                char c = buffer[i] ^ options.key[i % options.key_length];
                fseek(file, -1, SEEK_CUR);
                fwrite(&c, 1, 1, file);
            }
        }
    } else if (file_mode[0] == 'd' || file_mode[0] == 'D') {
        while ((buffer_size = fread(buffer, 1, 1024, file)) > 0) {
            int i;
            for (i = 0; i < buffer_size; i++) {
                char c = buffer[i] ^ options.key[i % options.key_length];
                fprintf(stdout, "%c", c);
            }
        }
    } else {
        printf("Invalid file mode: %s\n", file_mode);
        return 1;
    }

    free(buffer);
    fclose(file);

    return 0;
}