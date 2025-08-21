//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_LEN 16

void encrypt(char* str, char* key) {
    int i, j, n = strlen(str);
    for (i = 0, j = 0; i < n; i++, j++) {
        if (j == KEY_LEN)
            j = 0;
        str[i] = str[i] ^ key[j];
    }
}

void decrypt(char* str, char* key) {
    int i, j, n = strlen(str);
    for (i = 0, j = 0; i < n; i++, j++) {
        if (j == KEY_LEN)
            j = 0;
        str[i] = str[i] ^ key[j];
    }
}

int main() {
    char* input_file = "input.txt";
    char* output_file = "output.txt";
    char* key = "happyhappyjoyjoy";
    char* buffer = NULL;
    FILE* in = NULL;
    FILE* out = NULL;
    size_t len = 0;
    ssize_t bytes_read = 0;

    in = fopen(input_file, "rb");
    if (in == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    out = fopen(output_file, "wb");
    if (out == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(in);
        exit(1);
    }

    while ((bytes_read = fread(buffer, 1, len, in))!= 0) {
        buffer[bytes_read] = '\0';
        encrypt(buffer, key);
        fwrite(buffer, 1, bytes_read, out);
    }

    fclose(in);
    fclose(out);

    printf("File encryption complete!\n");
    return 0;
}