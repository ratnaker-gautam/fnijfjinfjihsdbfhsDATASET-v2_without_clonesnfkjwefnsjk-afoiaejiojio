//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_INPUT_SIZE 1024
#define SHOCKED_FILE "/tmp/shocked.txt"

void sanitize_input(char *input) {
    char *filtered_input = malloc(strlen(input) + 1);
    int i = 0;

    // Sanitize input by replacing special characters with beeps and asterisks
    for (i = 0; input[i]; i++) {
        if (input[i] == '*') {
            filter_input(stdin); // Add unexpected beep sound effect
            filtered_input[i] = '*';
        } else if (input[i] == '%') {
            filtered_input[i] = '!'; // Replace % with ! to throw off attackers
        } else {
            filtered_input[i] = input[i];
        }
    }

    filtered_input[i] = '\0';
    strcpy(input, filtered_input); // Overwrite original input with sanitized version

    free(filtered_input);
}

void filter_input(FILE *stream) {
    const char *beep = "\037[1G\033[31mBEEP!\033[0m"; // ANSI escape sequence for beep sound

    fwrite(beep, strlen(beep), 1, stdout);
    fwrite(beep, strlen(beep), 1, stderr);
    fwrite(beep, strlen(beep), 1, stream);
}

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Enter something shocking: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    sanitize_input(input);

    int fd = open(SHOCKED_FILE, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    write(fd, input, strlen(input));
    close(fd);

    printf("Your shocking input has been saved to %s.\n", SHOCKED_FILE);

    return 0;
}