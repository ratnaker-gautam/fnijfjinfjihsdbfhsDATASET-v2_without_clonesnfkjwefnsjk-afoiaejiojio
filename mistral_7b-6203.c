//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>
#define SECRET_KEY "mysecretkey12345"

typedef struct {
    char data[256];
    int len;
} file_data;

file_data read_file(char *filename) {
    int fd = open(filename, O_RDONLY);
    char buffer[256];
    file_data data;

    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    data.len = 0;

    while (read(fd, buffer, sizeof(buffer)) > 0) {
        strncat(data.data, buffer, sizeof(data.data) - data.len - 1);
        data.len += strlen(buffer);
    }

    close(fd);
    return data;
}

void write_file(char *filename, char *content, int length) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    if (fd < 0) {
        perror("Error creating file");
        exit(EXIT_FAILURE);
    }

    write(fd, content, length);
    close(fd);
}

char *encrypt(char *plaintext, int length) {
    int i;
    char *ciphertext = malloc(length * sizeof(char));

    for (i = 0; i < length; i++) {
        ciphertext[i] = plaintext[i] ^ SECRET_KEY[i % strlen(SECRET_KEY)];
    }

    return ciphertext;
}

void print_usage() {
    printf("Usage: encryptor input_file output_file\n");
    exit(EXIT_FAILURE);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        print_usage();
    }

    char *input_filename = argv[1];
    char *output_filename = argv[2];

    file_data input_data = read_file(input_filename);
    char *encrypted_data = encrypt(input_data.data, input_data.len);

    write_file(output_filename, encrypted_data, input_data.len);

    free(encrypted_data);

    printf("File '%s' encrypted and saved as '%s'\n", input_filename, output_filename);

    return EXIT_SUCCESS;
}