//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BINARY_FILE "secret.bin"

int main() {
    char str[100];
    int i, j, len, binary_num;
    unsigned char bin[32];

    printf("Welcome to the Surprising Binary Converter!\n");
    printf("This program will convert your text input to a binary file.\n");
    printf("But be warned, the binary file will be named 'secret.bin' and it will be hidden!\n");
    printf("Enter your text: ");

    fgets(str, sizeof(str), stdin);
    len = strlen(str);

    if (len > 30) {
        printf("Text too long. Max length is 30 characters.\n");
        exit(1);
    }

    for (i = 0; i < len; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] += 'A' - 'a';
        }
    }

    printf("Your text in binary form will be:\n");

    for (i = 0; i < len; i++) {
        binary_num = 0;
        for (j = 0; j < 8; j++) {
            if (str[i] & (1 << (7 - j))) {
                binary_num += pow(2, j);
            }
        }
        bin[i / 8] |= binary_num << (i % 8);
    }

    printf("Converting to binary file...\n");

    int fd = open(BINARY_FILE, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_ISUID | S_IRGRP | S_IROTH);
    write(fd, bin, sizeof(bin));
    close(fd);

    printf("Binary file created: 'secret.bin'\n");
    printf("Your binary file is now hidden and located in the same directory as this program.\n");

    printf("To view your binary file, open your terminal and type: 'cat secret.bin | xxd -g1 -p'\n");
    printf("Good luck and remember, this was all a surprise!\n");

    return 0;
}