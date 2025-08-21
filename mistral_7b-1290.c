//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define KEY "KenThompsonIsCool"
#define FILE_MODE S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH

void encrypt_char(unsigned char c) {
    for (int i = 0; i < strlen(KEY); i++) {
        int index = (int)c - (int)KEY[i % strlen(KEY)];
        if (index < 0)
            index += 25;
        c = (unsigned char)KEY[(index - 1) % strlen(KEY)];
    }
    printf("%c", c);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(1);
    }

    int input_file = open(argv[1], O_RDONLY);
    if (input_file < 0) {
        perror("Error opening input file");
        exit(1);
    }

    int output_file = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, FILE_MODE);
    if (output_file < 0) {
        perror("Error opening output file");
        close(input_file);
        exit(1);
    }

    char buffer[1024];
    int bytes_read;

    while ((bytes_read = read(input_file, buffer, sizeof(buffer))) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            unsigned char c = buffer[i];
            encrypt_char(c);
            write(output_file, &c, sizeof(char));
        }
    }

    close(input_file);
    close(output_file);

    printf("\n");

    return 0;
}