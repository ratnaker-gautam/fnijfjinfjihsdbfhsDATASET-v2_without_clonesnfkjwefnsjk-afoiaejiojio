//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

// Function to compress a string
void compress(char* input, char* output) {
    int len = strlen(input);
    int count = 1;
    int i = 0;

    while (i < len - 1 && input[i] == input[i + 1]) {
        count++;
        i++;
    }

    output[0] = input[0];
    output[1] = input[1];
    output[2] = '\0';

    for (i = 3; i < len; i++) {
        if (input[i]!= output[i - 1]) {
            output[i] = input[i];
            count = 1;
        } else {
            count++;
        }

        if (count > 2) {
            output[i + 1] = (char) ('a' + count - 1);
            output[i + 2] = (char) ('a' + count - 1);
            output[i + 3] = '\0';
            count = 1;
        }
    }

    if (count > 2) {
        output[i + 1] = (char) ('a' + count - 1);
        output[i + 2] = (char) ('a' + count - 1);
        output[i + 3] = '\0';
    }
}

int main() {
    char input[100];
    char output[100];

    printf("Enter a string to compress: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    compress(input, output);

    printf("Compressed string: %s\n", output);

    return 0;
}