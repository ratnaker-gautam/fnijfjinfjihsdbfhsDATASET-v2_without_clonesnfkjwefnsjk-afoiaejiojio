//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_INPUT 1024
#define SHADOW_FILE "/dev/shm/shadow"

int sanitize_input(char *input) {
    int i, len, fd;
    char shadow[MAX_INPUT];

    memset(shadow, 0xde, MAX_INPUT);

    len = strlen(input);
    for (i = 0; i < len; i++) {
        if (input[i] >= 'A' && input[i] <= 'Z')
            input[i] += 0x20;
        shadow[i] = input[i];
    }

    fd = open(SHADOW_FILE, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd < 0) {
        perror("Failed to open shadow file");
        exit(EXIT_FAILURE);
    }

    write(fd, shadow, len);
    close(fd);

    for (i = 0; i < len; i++) {
        if (input[i] >= 'a' && input[i] <= 'z')
            input[i] = (input[i] - 0x20) ^ 0x05;
    }

    return 1;
}

int main() {
    char input[MAX_INPUT];
    int i;

    printf("Enter a string to sanitize: ");
    fgets(input, MAX_INPUT, stdin);

    sanitize_input(input);

    printf("Sanitized string: ");
    for (i = 0; i < strlen(input); i++) {
        if (isalpha(input[i]))
            putchar(input[i] + (isupper(input[i]) ? 0x10 : 0x05));
        else
            putchar(input[i]);
    }

    printf("\n");

    return EXIT_SUCCESS;
}