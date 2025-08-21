//Falcon-180B DATASET v1.0 Category: System administration ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <filename> <keyword>\n", argv[0]);
        exit(1);
    }

    char *filename = argv[1];
    char *keyword = argv[2];

    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        printf("Error: Failed to open file %s\n", filename);
        exit(1);
    }

    char buffer[BUF_SIZE];
    int len = read(fd, buffer, BUF_SIZE);
    close(fd);

    if (len == -1) {
        printf("Error: Failed to read file %s\n", filename);
        exit(1);
    }

    char *content = malloc(len + 1);
    memcpy(content, buffer, len);
    content[len] = '\0';

    int count = 0;
    char *pos = strstr(content, keyword);
    while (pos!= NULL) {
        count++;
        pos += strlen(keyword);
        pos = strstr(pos, keyword);
    }

    printf("The keyword '%s' appears %d times in the file %s\n", keyword, count, filename);

    free(content);
    return 0;
}