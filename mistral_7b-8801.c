//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define ENCRYPTION_KEY 3
#define FILE_MODE 0644
#define BUFFER_SIZE 1024

// Function to encrypt a single character using Caesar Cipher method
char encrypt_char(char c) {
    return isalpha(c) ? (char)(((isupper(c) ? 'A' : 'a') + ENCRYPTION_KEY - 'A') % 26 + 'A') : c;
}

// Function to read input file and encrypt its contents
void encrypt_file(const char *input_file, const char *output_file) {
    int fd_input, fd_output;
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    fd_input = open(input_file, O_RDONLY);
    if (fd_input < 0) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    fd_output = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, FILE_MODE);
    if (fd_output < 0) {
        perror("Error opening output file");
        close(fd_input);
        exit(EXIT_FAILURE);
    }

    while ((bytes_read = read(fd_input, buffer, BUFFER_SIZE)) > 0) {
        ssize_t i;
        for (i = 0; i < bytes_read; ++i) {
            buffer[i] = encrypt_char(buffer[i]);
        }

        write(fd_output, buffer, bytes_read);
    }

    close(fd_input);
    close(fd_output);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    encrypt_file(argv[1], argv[2]);
    printf("File '%s' has been encrypted and saved as '%s'\n", argv[1], argv[2]);

    return EXIT_SUCCESS;
}