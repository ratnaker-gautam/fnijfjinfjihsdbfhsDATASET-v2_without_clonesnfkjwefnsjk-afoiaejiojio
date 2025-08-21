//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

#define BUFFER_SIZE 1024
#define MAX_REPEAT 10

typedef struct {
    uint8_t value;
    uint8_t repeat;
} repeat_t;

void compress(char *input, int len) {
    repeat_t *repeats = calloc(MAX_REPEAT, sizeof(repeats[0]));
    int i, j, repeat_count = 0;

    for (i = 0; i < len; i++) {
        if (i > 0 && input[i] == input[i - 1]) {
            repeat_count++;
            if (repeat_count > MAX_REPEAT) {
                break;
            }
            repeats[repeat_count].value = input[i];
            repeats[repeat_count].repeat = repeat_count;
        } else {
            repeat_count = 0;
        }
    }

    for (i = 0; i < MAX_REPEAT; i++) {
        if (repeats[i].repeat > 0) {
            for (j = 0; j < repeats[i].repeat; j++) {
                input[i * repeats[i].repeat + j] = repeats[i].value;
            }
        }
    }

    free(repeats);
}

int main() {
    char input[] = "Hello World! How are you today?";
    int len = strlen(input);

    compress(input, len);

    printf("Compressed string: ");
    for (int i = 0; i < len; i++) {
        printf("%c", input[i]);
    }
    printf("\n");

    return 0;
}