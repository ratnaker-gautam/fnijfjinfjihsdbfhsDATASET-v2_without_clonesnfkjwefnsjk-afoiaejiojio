//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#define MAX_STR_LEN 1024
#define MAX_BUF_LEN 4096

void secure_strcpy(char *dst, const char *src) {
    size_t src_len = strlen(src);
    size_t dst_len = strlen(dst);

    assert(dst_len + src_len <= MAX_BUF_LEN);

    memcpy(dst, src, src_len);

    // null terminate the destination string
    dst[src_len] = '\0';
}

void secure_strcat(char *dst, const char *src) {
    size_t dst_len = strlen(dst);
    size_t src_len = strlen(src);

    assert(dst_len + src_len <= MAX_BUF_LEN);

    memcpy(dst + dst_len, src, src_len);

    // null terminate the destination string
    dst[dst_len + src_len] = '\0';
}

void secure_strncpy(char *dst, const char *src, size_t len) {
    assert(len <= MAX_STR_LEN);

    memcpy(dst, src, len);

    // null terminate the destination string
    dst[len] = '\0';
}

int main() {
    char dst[MAX_STR_LEN];
    char src1[] = "Hello";
    char src2[] = "World!";

    secure_strcpy(dst, src1);
    secure_strcat(dst, src2);

    printf("Result: %s\n", dst);

    return 0;
}