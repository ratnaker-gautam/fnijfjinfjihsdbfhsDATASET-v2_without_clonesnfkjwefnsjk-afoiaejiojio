//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: excited
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX_LINE_LENGTH 1000

void compress(char *input, char *output) {
    int i, j, k, len, count = 0, max_count = 0;
    char output_char, previous_char;
    char output_buffer[MAX_LINE_LENGTH];

    // Get length of input string
    len = strlen(input);

    // Initialize output string
    output[0] = '\0';

    // Traverse input string and count consecutive characters
    for (i = 1; i < len; i++) {
        if (input[i]!= input[i-1]) {
            count = 1;
        } else {
            count++;
        }

        if (count > max_count) {
            max_count = count;
        }
    }

    // Generate output string with repeated characters
    for (i = 0; i < len; i++) {
        output_char = input[i];
        output_buffer[0] = output_char;

        for (j = 1; j < max_count; j++) {
            if (output_char == input[i+j]) {
                output_buffer[j] = output_char;
            } else {
                break;
            }
        }

        output_buffer[j+1] = '\0';
        strcat(output, output_buffer);
        count = 1;
    }

    // Write output string to file
    FILE *output_file = fopen("compressed.txt", "w");
    if (output_file == NULL) {
        printf("Error opening file for writing.\n");
        exit(1);
    }
    fprintf(output_file, "%s", output);
    fclose(output_file);
}

int main() {
    char input[MAX_LINE_LENGTH];
    char output[MAX_LINE_LENGTH];

    // Get input string from user
    printf("Enter a string: ");
    fgets(input, MAX_LINE_LENGTH, stdin);

    // Call compress function
    compress(input, output);

    // Print compressed string
    printf("Compressed string: %s\n", output);

    return 0;
}