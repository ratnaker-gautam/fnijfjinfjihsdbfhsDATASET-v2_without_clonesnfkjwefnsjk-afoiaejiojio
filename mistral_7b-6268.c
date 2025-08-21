//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    FILE *inputFile = NULL;
    FILE *outputFile = NULL;
    char inputLine[1024];
    char *errorSubstring = "ERROR";
    size_t inputFileSize;

    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        perror("Could not open input file.");
        return 1;
    }

    inputFileSize = fseek(inputFile, 0, SEEK_END);
    fseek(inputFile, 0, SEEK_SET);

    outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        perror("Could not open output file.");
        fclose(inputFile);
        return 1;
    }

    while (fgets(inputLine, sizeof(inputLine), inputFile)) {
        size_t errorSubstringLength = strlen(errorSubstring);
        if (strstr(inputLine, errorSubstring) != NULL) {
            // Reverse the line
            for (size_t i = 0; i < strlen(inputLine) / 2; i++) {
                char temp = inputLine[i];
                inputLine[i] = inputLine[strlen(inputLine) - i - 1];
                inputLine[strlen(inputLine) - i - 1] = temp;
            }
            // Write the reversed line to the output file
            fprintf(outputFile, "%s", inputLine);
        } else {
            // Write the line to the output file as it is
            fprintf(outputFile, "%s", inputLine);
        }
    }

    fclose(inputFile);
    fclose(outputFile);

    return 0;
}