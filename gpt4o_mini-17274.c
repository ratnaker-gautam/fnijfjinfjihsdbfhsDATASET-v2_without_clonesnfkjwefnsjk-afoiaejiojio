//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define INITIAL_BUFFER_SIZE 2048

// Function prototypes
char* beautify_html(const char* inputFilePath);
void clear_buffer(char* buffer, int size);
char* reallocate_buffer(char* buffer, size_t newSize);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input-html-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char* beautifiedHtml = beautify_html(argv[1]);
    if (beautifiedHtml == NULL) {
        fprintf(stderr, "Error processing the HTML file.\n");
        return EXIT_FAILURE;
    }

    // Write beautified HTML to a new file
    char outputFilePath[256];
    snprintf(outputFilePath, sizeof(outputFilePath), "%s.beautified.html", argv[1]);
    FILE* outputFile = fopen(outputFilePath, "w");
    if (!outputFile) {
        perror("Failed to create output file");
        free(beautifiedHtml);
        return EXIT_FAILURE;
    }

    fprintf(outputFile, "%s", beautifiedHtml);
    fclose(outputFile);
    free(beautifiedHtml);

    printf("Successfully beautified HTML is saved in: %s\n", outputFilePath);
    return EXIT_SUCCESS;
}

char* beautify_html(const char* inputFilePath) {
    FILE* inputFile = fopen(inputFilePath, "r");
    if (!inputFile) {
        perror("Failed to open input file");
        return NULL;
    }

    size_t bufferSize = INITIAL_BUFFER_SIZE;
    char* buffer = (char*)malloc(bufferSize);
    if (!buffer) {
        fclose(inputFile);
        perror("Memory allocation failed");
        return NULL;
    }
    
    char line[MAX_LINE_LENGTH];
    size_t index = 0;
    while (fgets(line, sizeof(line), inputFile)) {
        clear_buffer(buffer, bufferSize);
        char* ptr = line;
        
        // Simple beautifying process
        while (*ptr) {
            // Skip spaces
            while (*ptr == ' ') {
                ptr++;
            }

            // Add opening/closing tags properly
            if (*ptr == '<') {
                if (index > 0 && buffer[index - 1] != '\n') {
                    buffer[index++] = '\n';
                }
                while (*ptr && *ptr != '>') {
                    buffer[index++] = *ptr++;
                }
                if (*ptr == '>') {
                    buffer[index++] = *ptr++;
                }
                buffer[index++] = '\n'; // New line after the tag
            } else {
                // Regular text
                buffer[index++] = *ptr++;
            }

            // Reallocate if necessary
            if (index >= bufferSize - 1) {
                buffer = reallocate_buffer(buffer, bufferSize * 2);
                if (!buffer) {
                    fclose(inputFile);
                    return NULL;
                }
                bufferSize *= 2;
            }
        }
        
        // Store beautified line in the final output buffer
        buffer[index] = '\0';
        if (index > 0) {
            printf("%s", buffer); // Print to stdout for debugging
        }
    }

    fclose(inputFile);
    return buffer;
}

void clear_buffer(char* buffer, int size) {
    for (int i = 0; i < size; i++) {
        buffer[i] = '\0';
    }
}

char* reallocate_buffer(char* buffer, size_t newSize) {
    char* newBuffer = (char*)realloc(buffer, newSize);
    if (!newBuffer) {
        free(buffer);
        perror("Memory reallocation failed");
        return NULL;
    }
    return newBuffer;
}