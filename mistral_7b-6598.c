//MISTRAL-7B DATASET v1.0 Category: Recursive ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_DEPTH 10
#define FILE_NAME "curious_file.txt"

typedef struct curious_tag {
    int depth;
    char str[100];
} curious_t;

void curious_func(curious_t *cur, int depth);

int main(void) {
    curious_t cur = {0, ""};

    printf("Curious recursion starts now...\n");

    curious_func(&cur, 0);

    printf("Curious recursion ends now...\n");

    return EXIT_SUCCESS;
}

void curious_func(curious_t *cur, int depth) {
    if (depth >= MAX_DEPTH) {
        printf("Maximum recursion depth reached!\n");
        return;
    }

    cur->depth = depth + 1;
    sprintf(cur->str, "%sCurious recursion depth %d: %p\n", cur->str, depth, &cur);

    printf("%s", cur->str);

    int fd = open(FILE_NAME, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd < 0) {
        perror("Error opening file");
        return;
    }

    if (write(fd, cur->str, strlen(cur->str)) < 0) {
        perror("Error writing to file");
        return;
    }

    close(fd);

    curious_func(cur, depth + 1);
}