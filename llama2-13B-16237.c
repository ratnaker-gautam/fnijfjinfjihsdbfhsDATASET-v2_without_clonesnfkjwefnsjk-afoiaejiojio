//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: active
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 1024
#define MAX_REPEAT 16

void compress(char *input, char *output) {
    int i, j, repeat, length;
    char temp[MAX_LENGTH];

    // Step 1: Find the longest repeating sequence
    for (i = 0; i < strlen(input); i++) {
        repeat = 1;
        for (j = i + 1; j < strlen(input); j++) {
            if (input[i] == input[j]) {
                repeat++;
            } else {
                break;
            }
        }
        if (repeat > MAX_REPEAT) {
            repeat = MAX_REPEAT;
        }
        temp[i] = input[i];
        for (j = i + 1; j < repeat; j++) {
            temp[j] = input[i];
        }
    }

    // Step 2: Compress the input string
    for (i = 0; i < strlen(input); i++) {
        length = 0;
        for (j = i + 1; j < strlen(input); j++) {
            if (input[i] == input[j]) {
                length++;
            } else {
                break;
            }
        }
        output[i] = temp[length];
    }
}

int main() {
    char input[] = "aaabaaaacccccccc";
    char output[strlen(input)];

    compress(input, output);
    printf("Compressed string: %s\n", output);

    return 0;
}