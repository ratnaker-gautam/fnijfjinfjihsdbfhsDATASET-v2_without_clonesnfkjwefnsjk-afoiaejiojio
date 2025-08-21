//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define KEY "MySecretKey123"

void encrypt_char(char *input, char key) {
    char encrypted;
    encrypted = input[0] ^ key;
    input[0] = encrypted;
}

void encrypt_file(char *input_file, char *output_file) {
    int fd_input, fd_output;
    char ch;
    fd_input = open(input_file, O_RDONLY);
    fd_output = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    if (fd_input < 0 || fd_output < 0) {
        perror("Error opening files");
        exit(1);
    }

    while (read(fd_input, &ch, sizeof(char))) {
        encrypt_char(&ch, KEY[0]);
        write(fd_output, &ch, sizeof(char));
        for (int i = 1; KEY[i] != '\0'; i++) {
            encrypt_char(&ch, KEY[i]);
        }
    }

    close(fd_input);
    close(fd_output);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    encrypt_file(argv[1], argv[2]);
    printf("File encrypted successfully!\n");
    return 0;
}

#ifdef TEST
int main(void) {
    char input[] = "Hello, World!";
    char output[strlen(input) + 1];

    encrypt_file(input, output);
    printf("Original: %s\nEncrypted: %s\n", input, output);

    return 0;
}
#endif