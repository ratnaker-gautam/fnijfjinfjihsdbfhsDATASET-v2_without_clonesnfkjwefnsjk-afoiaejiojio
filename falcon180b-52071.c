//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

/* Function to compress the input string */
char* compress(char* input) {
    int i, j;
    char* output = (char*) malloc(sizeof(char) * (strlen(input) + 1));
    output[0] = '\0';

    i = 0;
    while (input[i]!= '\0') {
        j = i;
        while (input[i] == input[i + 1]) {
            i++;
        }
        sprintf(&output[j], "%d%c", i - j, input[i]);
        i++;
    }

    return output;
}

/* Function to decompress the input string */
char* decompress(char* input) {
    int i, j;
    char* output = (char*) malloc(sizeof(char) * (strlen(input) + 1));
    output[0] = '\0';

    i = 0;
    while (input[i]!= '\0') {
        if (input[i] >= '0' && input[i] <= '9') {
            j =atoi(&input[i]);
            while (j-- > 0) {
                strcat(output, &input[i + 1]);
            }
            i += j + 1;
        } else {
            strcat(output, &input[i]);
            i++;
        }
    }

    return output;
}

int main() {
    char* input = "aaabbbbbcc";
    char* compressed = compress(input);
    char* decompressed = decompress(compressed);

    printf("Input string: %s\n", input);
    printf("Compressed string: %s\n", compressed);
    printf("Decompressed string: %s\n", decompressed);

    return 0;
}