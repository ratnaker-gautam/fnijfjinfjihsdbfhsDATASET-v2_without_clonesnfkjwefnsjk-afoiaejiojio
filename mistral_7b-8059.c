//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAGIC_NUMBER 0xDEAD_BEEF

struct enchanted_beans {
    unsigned char bean;
    unsigned char toff;
};

unsigned char* read_file(const char* filename, size_t* size) {
    FILE* fp = fopen(filename, "rb");
    size_t length = 0;
    unsigned char* buffer = NULL;

    if (fp == NULL) {
        perror("Could not open file");
        return NULL;
    }

    fseek(fp, 0, SEEK_END);
    length = ftell(fp);
    rewind(fp);

    buffer = malloc(length);
    if (buffer == NULL) {
        perror("Could not allocate memory");
        fclose(fp);
        return NULL;
    }

    size_t bytes_read = fread(buffer, 1, length, fp);
    fclose(fp);

    if (bytes_read != length) {
        perror("Could not read entire file");
        free(buffer);
        return NULL;
    }

    *size = length;
    return buffer;
}

void enchant_and_sum(unsigned char* data, size_t size, unsigned char* result) {
    for (size_t i = 0; i < size; ++i) {
        struct enchanted_beans bean = { data[i], i };
        data[i] = bean.toff;
        result[i / 2] ^= bean.bean;
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <binary_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char* filename = argv[1];
    size_t size;
    unsigned char* data = read_file(filename, &size);

    if (data == NULL) {
        perror("Could not read file");
        return EXIT_FAILURE;
    }

    unsigned char result[size / 2 + 1];
    enchant_and_sum(data, size, result);

    printf("The checksum of %s is: ", filename);
    for (size_t i = 0; i < (size / 2 + 1); ++i) {
        printf("%02X", result[i]);
    }
    printf("\n");

    free(data);
    return EXIT_SUCCESS;
}