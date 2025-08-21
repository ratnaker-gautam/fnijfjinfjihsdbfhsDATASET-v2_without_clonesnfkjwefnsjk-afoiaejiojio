//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE 4096
#define MAX_LEN 4096

typedef struct {
    int len;
    int code;
} Code;

Code code[MAX_CODE];

void init_code() {
    int i;
    for (i = 0; i < MAX_CODE; i++) {
        code[i].len = 0;
        code[i].code = 0;
    }
}

int find_code(int len) {
    int i;
    for (i = 0; i < MAX_CODE; i++) {
        if (code[i].len == len) {
            return i;
        }
    }
    return -1;
}

void encode(char *str, int n) {
    int len = strlen(str);
    int code_len = len + 2;
    char code_str[code_len];
    sprintf(code_str, "%d:%s", len, str);
    int code_index = find_code(code_len);
    if (code_index == -1) {
        code_index = 0;
        code[code_index].len = code_len;
        code[code_index].code = code_index;
    }
    printf("%d:%s\n", code_index, code_str);
}

void decode(char *str) {
    int code_index = atoi(str);
    if (code[code_index].len == 0) {
        printf("Error: Invalid code\n");
        return;
    }
    char *ptr = strchr(str, ':') + 1;
    int len = atoi(ptr);
    printf("%s\n", ptr + 2);
}

int main() {
    init_code();
    char *str = "Hello, world!";
    encode(str, strlen(str));
    decode(str);
    return 0;
}