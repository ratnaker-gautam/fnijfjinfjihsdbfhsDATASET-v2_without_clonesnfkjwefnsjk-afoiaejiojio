//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_LENGTH 1024
#define MAX_ATTEMPTS 5

int my_strlen(const char *str) {
    int len = 0;
    while (*str++) {
        len++;
    }
    return len;
}

int my_strcpy(char *dest, const char *src) {
    int len = my_strlen(src);
    if (len > MAX_LENGTH) {
        errno = E2BIG;
        return -1;
    }
    strcpy(dest, src);
    return 0;
}

int my_strcat(char *dest, const char *src) {
    int len = my_strlen(dest);
    int src_len = my_strlen(src);
    if (len + src_len > MAX_LENGTH) {
        errno = E2BIG;
        return -1;
    }
    strcat(dest, src);
    return 0;
}

int main() {
    char dest[MAX_LENGTH];
    char src1[] = "Hello, world!";
    char src2[] = "This is a longer string";

    // Test my_strcpy()
    if (my_strcpy(dest, src1) == -1) {
        perror("my_strcpy() failed");
        return 1;
    }
    printf("my_strcpy(): %s\n", dest);

    // Test my_strcat()
    if (my_strcat(dest, src2) == -1) {
        perror("my_strcat() failed");
        return 1;
    }
    printf("my_strcat(): %s\n", dest);

    // Test with overflow
    char *overflow = dest;
    *overflow = 'x';
    if (my_strcpy(overflow, src1) == 0) {
        printf("my_strcpy() succeeded with overflow\n");
    } else {
        printf("my_strcpy() failed with overflow\n");
    }

    return 0;
}