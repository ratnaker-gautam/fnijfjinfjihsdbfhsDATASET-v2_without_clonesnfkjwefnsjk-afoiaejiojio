//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void encodeRLE(const char* input, char* output) {
    int count, i, length = strlen(input);
    int position = 0;

    for (i = 0; i < length; i++) {
        count = 1;

        // Count occurrences of each character
        while (i < length - 1 && input[i] == input[i + 1]) {
            count++;
            i++;
        }

        // Store the character and the count
        position += sprintf(output + position, "%c%d", input[i], count);
    }
}

void decodeRLE(const char* input, char* output) {
    int i, j = 0;
    int length = strlen(input);

    for (i = 0; i < length; i++) {
        char ch = input[i];
        // Move to the next character after the one that we just read
        i++;
        int count = 0;

        // Read the subsequent digits to form the count
        while (i < length && input[i] >= '0' && input[i] <= '9') {
            count = count * 10 + (input[i] - '0');
            i++;
        }
        i--; // Move back one because of the loop increment

        // Write the character 'count' times into the output
        for (int k = 0; k < count; k++) {
            output[j++] = ch;
        }
    }
    output[j] = '\0'; // Null terminate the string
}

int main() {
    // Example usage
    char inputString[100];
    char encodedString[200];
    char decodedString[100];

    printf("Enter a string to compress: ");
    fgets(inputString, sizeof(inputString), stdin);
    // Remove newline character, if present
    inputString[strcspn(inputString, "\n")] = 0;

    // Encode the input string
    encodeRLE(inputString, encodedString);
    printf("Encoded string: %s\n", encodedString);

    // Decode the encoded string
    decodeRLE(encodedString, decodedString);
    printf("Decoded string: %s\n", decodedString);

    return 0;
}