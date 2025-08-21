//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024
#define REPEAT_THRESHOLD 4

typedef struct {
    char *string;
    int len;
} String;

void compress(String *str) {
    int i, j, k, repeat = 0;
    char c, prev_c = '\0';

    for (i = 0; i < str->len; i++) {
        c = str->string[i];

        if (c == prev_c) {
            repeat++;

            if (repeat >= REPEAT_THRESHOLD) {
                for (j = 0; j < repeat; j++) {
                    str->string[i + j] = c;
                }
                i += repeat - 1;
                repeat = 0;
            }
        } else {
            prev_c = c;
            repeat = 0;
        }
    }
}

void decompress(String *str) {
    int i, j, k;
    char c, prev_c = '\0';

    for (i = 0; i < str->len; i++) {
        c = str->string[i];

        if (c == prev_c) {
            j = 0;
            while (str->string[i + j] == c) {
                j++;
            }
            i += j;
            prev_c = c;
        } else {
            prev_c = c;
        }
    }
}

int main() {
    String str = {"Hello World"};

    compress(&str);
    printf("Compressed string: %s\n", str.string);

    decompress(&str);
    printf("Original string: %s\n", str.string);

    return 0;
}