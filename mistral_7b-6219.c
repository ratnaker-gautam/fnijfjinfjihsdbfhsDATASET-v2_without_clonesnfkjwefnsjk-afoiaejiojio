//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MIN(x, y) (((x) < (y)) ? (x) : (y))

void paranoid_strcpy(char *dest, const char *src, size_t size) {
    size_t i;
    size_t src_len = MIN(size, strlen(src) + 1);

    if (src == NULL || dest == NULL) {
        fprintf(stderr, "Error: Invalid input pointers.\n");
        exit(EXIT_FAILURE);
    }

    if (size < src_len) {
        fprintf(stderr, "Error: Destination string is too short.\n");
        exit(EXIT_FAILURE);
    }

    for (i = 0; i < src_len - 1 && src[i] != '\0'; i++) {
        dest[i] = src[i];
    }

    dest[i] = '\0';
}

void paranoid_strcat(char *dest, const char *src, size_t size) {
    size_t dest_len = strlen(dest);
    size_t src_len = MIN(size, strlen(src) + 1);

    if (dest == NULL || src == NULL) {
        fprintf(stderr, "Error: Invalid input pointers.\n");
        exit(EXIT_FAILURE);
    }

    if (size < dest_len + src_len) {
        fprintf(stderr, "Error: Destination string is too short.\n");
        exit(EXIT_FAILURE);
    }

    strncat(dest + dest_len, src, size - dest_len);
}

void paranoid_strncmp(const char *str1, const char *str2, size_t n) {
    if (str1 == NULL || str2 == NULL) {
        fprintf(stderr, "Error: Invalid input pointers.\n");
        exit(EXIT_FAILURE);
    }

    if (n == 0) {
        printf("Strings are empty or null.\n");
        exit(EXIT_FAILURE);
    }

    int result = strncmp(str1, str2, n);

    if (result != 0) {
        printf("Strings do not match.\n");
        exit(EXIT_FAILURE);
    }
}

int main() {
    char str1[100] = "";
    char str2[100] = "";

    printf("Enter the first string: ");
    fgets(str1, sizeof(str1), stdin);

    printf("Enter the second string: ");
    fgets(str2, sizeof(str2), stdin);

    paranoid_strcpy(str1, str2, sizeof(str1));
    paranoid_strcat(str1, "World", sizeof(str1));

    paranoid_strncmp(str1, "HelloWorld", 6);

    printf("Result: %s\n", str1);

    return 0;
}