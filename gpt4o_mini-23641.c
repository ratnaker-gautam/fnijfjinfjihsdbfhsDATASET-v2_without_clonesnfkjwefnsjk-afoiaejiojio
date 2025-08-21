//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256
#define WATERMARK "MYWATERMARK"

void printUsage() {
    printf("Digital Watermarking Program\n");
    printf("Usage: ./watermark <input_file> <output_file>\n");
    printf("This program embeds a watermark into a text file.\n");
}

int embedWatermark(const char *inputFile, const char *outputFile) {
    FILE *input = fopen(inputFile, "r");
    if (input == NULL) {
        fprintf(stderr, "Error: Could not open input file %s\n", inputFile);
        return -1;
    }

    // Open output file for writing
    FILE *output = fopen(outputFile, "w");
    if (output == NULL) {
        fprintf(stderr, "Error: Could not open output file %s\n", outputFile);
        fclose(input);
        return -1;
    }

    char buffer[MAX_CHARS];
    int watermarkLength = strlen(WATERMARK);
    
    // Read the input file content and write it to the output file
    while (fgets(buffer, sizeof(buffer), input) != NULL) {
        fputs(buffer, output);
    }

    // Embed the watermark at the end of the file
    fprintf(output, "\n%s\n", WATERMARK);

    fclose(input);
    fclose(output);
    return 0;
}

int verifyWatermark(const char *outputFile) {
    FILE *file = fopen(outputFile, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open output file %s\n", outputFile);
        return -1;
    }

    char buffer[MAX_CHARS];
    int found = 0;

    // Read line by line to check for the watermark
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (strstr(buffer, WATERMARK) != NULL) {
            found = 1;
            break;
        }
    }

    fclose(file);
    return found;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printUsage();
        return -1;
    }

    const char *inputFile = argv[1];
    const char *outputFile = argv[2];

    // Step 1: Embed the watermark
    printf("Embedding watermark...\n");
    if (embedWatermark(inputFile, outputFile) != 0) {
        return -1;
    }

    // Step 2: Verify the watermark
    printf("Verifying watermark...\n");
    if (verifyWatermark(outputFile)) {
        printf("Watermark verification successful. Watermark found!\n");
    } else {
        printf("Watermark verification failed. Watermark not found!\n");
    }

    return 0;
}