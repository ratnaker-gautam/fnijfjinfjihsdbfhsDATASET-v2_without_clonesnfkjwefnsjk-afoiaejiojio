//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_STRLEN 1024

void safe_strcpy(char *dest, const char *src) {
    assert(dest != NULL && src != NULL);
    size_t src_len = strlen(src);
    size_t dest_len = strlen(dest);
    if (dest_len >= MAX_STRLEN - src_len) {
        printf("Destination string too small\n");
        return;
    }
    strcpy(dest, src);
}

void safe_strcat(char *dest, const char *src) {
    assert(dest != NULL && src != NULL);
    size_t dest_len = strlen(dest);
    size_t src_len = strlen(src);
    if (dest_len >= MAX_STRLEN - src_len) {
        printf("Destination string too small\n");
        return;
    }
    strcat(dest, src);
}

void safe_strncat(char *dest, const char *src, size_t num) {
    assert(dest != NULL && src != NULL);
    size_t dest_len = strlen(dest);
    size_t src_len = strlen(src);
    if (dest_len >= MAX_STRLEN - src_len) {
        printf("Destination string too small\n");
        return;
    }
    strncat(dest, src, num);
}

int main() {
    char dest[MAX_STRLEN];
    char src1[] = "Hello, world!";
    char src2[] = "This is a test.";

    safe_strcpy(dest, src1);
    safe_strcat(dest, src2);
    safe_strncat(dest, src2, 10);

    printf("%s\n", dest);

    return 0;
}