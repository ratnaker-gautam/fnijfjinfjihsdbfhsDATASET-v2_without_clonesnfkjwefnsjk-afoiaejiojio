//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STRING_LENGTH 1024

void safe_strcpy(char *dest, const char *src) {
    if (dest == NULL || src == NULL) {
        return;
    }

    size_t dest_len = strlen(dest);
    size_t src_len = strlen(src);

    if (dest_len + src_len >= MAX_STRING_LENGTH) {
        fprintf(stderr, "String too long\n");
        return;
    }

    strcpy(dest, src);
}

void safe_strcat(char *dest, const char *src) {
    if (dest == NULL || src == NULL) {
        return;
    }

    size_t dest_len = strlen(dest);
    size_t src_len = strlen(src);

    if (dest_len + src_len >= MAX_STRING_LENGTH) {
        fprintf(stderr, "String too long\n");
        return;
    }

    strcat(dest, src);
}

int main() {
    char dest[MAX_STRING_LENGTH];
    char src1[] = "Hello, ";
    char src2[] = "world!";

    safe_strcpy(dest, src1);
    safe_strcat(dest, src2);

    printf("Result: %s\n", dest);

    return 0;
}