//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>

#define MAX_LINE_LENGTH 1024

void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

void print_enchanted(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (isalpha(str[i])) {
            putchar(toupper(str[i]));
        } else {
            putchar(str[i]);
        }
        if (i % 3 == len % 3 && i != len - 1) {
            putchar('*');
        }
    }
    putchar('\n');
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        puts("Usage: ./enchanted_forest <filename>");
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return 1;
    }

    char buffer[MAX_LINE_LENGTH];
    ssize_t bytes_read;
    while ((bytes_read = read(fd, buffer, MAX_LINE_LENGTH)) > 0) {
        buffer[bytes_read] = '\0'; // Null terminate the string

        // Perform transformation 1: Reverse the string
        reverse_string(buffer);

        // Perform transformation 2: Print in enchanted manner
        print_enchanted(buffer);
    }

    close(fd);
    return 0;
}