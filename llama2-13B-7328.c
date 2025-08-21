//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024
#define REP_FACTOR 2

void compression(char *input, char *output);

int main() {
    char input[] = "The quick brown fox jumps over the lazy dog";
    char output[MAX_LEN];

    compression(input, output);
    printf("Compressed string: %s\n", output);

    return 0;
}

void compression(char *input, char *output) {
    int i, j, k;
    int repeat = 0;
    int last = 0;
    char current = 0;

    for (i = 0; i < strlen(input); i++) {
        current = input[i];

        if (current == ' ' || current == '\t') {
            continue;
        }

        repeat = 1;
        for (j = i + 1; j < strlen(input); j++) {
            if (input[j] == current) {
                repeat++;
            } else {
                break;
            }
        }

        if (repeat > REP_FACTOR) {
            for (k = i; k < j; k++) {
                output[last] = current;
                last++;
            }
            i = j;
            repeat = 0;
        }
    }

    for (; i < strlen(input); i++) {
        output[last] = input[i];
        last++;
    }

    output[last] = 0;
}