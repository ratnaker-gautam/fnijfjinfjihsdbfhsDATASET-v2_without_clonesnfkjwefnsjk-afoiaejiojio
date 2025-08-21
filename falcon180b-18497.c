//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: all-encompassing
#include <stdio.h>

// Function to compress a string using run-length encoding
void runLengthEncode(char input[], char output[]) {
    int i = 0, j = 0;
    char count = 1;

    // Iterate through the input string
    while (input[i]) {
        if (i == 0 || input[i]!= input[i-1]) {
            // If the current character is different from the previous one,
            // write the character and reset the count
            output[j++] = input[i];
            count = 1;
        } else {
            // If the current character is the same as the previous one,
            // increment the count
            count++;
        }
        i++;
    }

    // Write the final count
    output[j++] = (char) count;
    output[j] = '\0';
}

// Function to decompress a string encoded using run-length encoding
void runLengthDecode(char input[], char output[]) {
    int i = 0, j = 0;
    char count;

    // Iterate through the input string
    while (input[i]) {
        if (input[i] >= '0' && input[i] <= '9') {
            // If the current character is a digit,
            // read the count and write the character that many times
            count = input[i] - '0';
            while (count-- > 0) {
                output[j++] = input[i+1];
            }
            i += 2;
        } else {
            // If the current character is a letter,
            // write it to the output string
            output[j++] = input[i++];
        }
    }

    // Add a null terminator to the output string
    output[j] = '\0';
}

int main() {
    char input[100], output[200];

    // Example input string
    strcpy(input, "aaabbbbbcc");

    // Compress the input string
    runLengthEncode(input, output);
    printf("Compressed string: %s\n", output);

    // Decompress the compressed string
    runLengthDecode(output, input);
    printf("Decompressed string: %s\n", input);

    return 0;
}