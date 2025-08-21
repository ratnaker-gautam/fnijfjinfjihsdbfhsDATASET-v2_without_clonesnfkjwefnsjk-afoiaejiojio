//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define KEY 5

// Function to apply Caesar Cipher encryption
void encrypt_content(char *content, int length) {
    for (int i = 0; i < length; i++) {
        if (content[i] >= 'A' && content[i] <= 'Z')
            content[i] = (char)(((int)content[i] + KEY - 65) % 26 + 65);
        else if (content[i] >= 'a' && content[i] <= 'z')
            content[i] = (char)(((int)content[i] + KEY - 97) % 26 + 97);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(1);
    }

    // Open input file
    int input_file = open(argv[1], O_RDONLY);
    if (input_file < 0) {
        perror("Error opening input file");
        exit(1);
    }

    struct stat file_stats;
    if (fstat(input_file, &file_stats) < 0) {
        perror("Error getting file size");
        exit(1);
    }

    char *input_content = (char *)calloc(file_stats.st_size, sizeof(char));
    if (!input_content) {
        perror("Error allocating memory for input content");
        exit(1);
    }

    ssize_t read_bytes = read(input_file, input_content, file_stats.st_size);
    if (read_bytes < 0) {
        perror("Error reading input file");
        free(input_content);
        exit(1);
    }

    close(input_file);

    // Encrypt the content
    encrypt_content(input_content, file_stats.st_size);

    // Open output file
    int output_file = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (output_file < 0) {
        perror("Error opening output file");
        free(input_content);
        exit(1);
    }

    // Write the encrypted content
    write(output_file, input_content, file_stats.st_size);

    close(output_file);
    free(input_content);

    printf("File '%s' has been encrypted and saved as '%s'\n", argv[1], argv[2]);

    return 0;
}