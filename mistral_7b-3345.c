//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_SIZE 1024

void my_strcpy(char *dest, char *src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void reverse_string(char *str, int length) {
    int i = 0;
    char temp;
    while (i < length / 2) {
        temp = str[i];
        str[i] = str[length - i - 1];
        str[length - i - 1] = temp;
        i++;
    }
}

int main(int argc, char **argv) {
    char str[MAX_SIZE] = {0};
    char reversed_str[MAX_SIZE] = {0};
    int fd = 0, ret = 0;
    struct stat file_stat = {0};

    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return -1;
    }

    if ((fd = open(argv[1], O_RDONLY)) < 0) {
        perror("Error opening file");
        return -1;
    }

    ret = read(fd, str, MAX_SIZE - 1);
    if (ret < 0) {
        perror("Error reading file");
        close(fd);
        return -1;
    }

    close(fd);

    my_strcpy(str + strlen(str) - 1, "\n"); // Add newline character at the end of the string

    printf("Original string: %s\n", str);

    printf("Length of string: %d\n", strlen(str));

    reverse_string(str, strlen(str));

    printf("Reversed string: %s\n", str);

    // Write reversed string to a file
    fd = open("reversed.txt", O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

    if (fd < 0) {
        perror("Error creating file");
        return -1;
    }

    ret = write(fd, str, strlen(str));
    if (ret < 0) {
        perror("Error writing to file");
        close(fd);
        return -1;
    }

    close(fd);

    printf("Reversed string written to reversed.txt\n");

    return 0;
}