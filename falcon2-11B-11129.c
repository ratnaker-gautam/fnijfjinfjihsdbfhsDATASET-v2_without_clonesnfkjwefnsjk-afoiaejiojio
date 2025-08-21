//Falcon2-11B DATASET v1.0 Category: Metadata Extractor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to extract metadata from a C source code file
void extract_metadata(const char* filename) {
    // Open the source code file
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", filename);
        return;
    }
    
    // Initialize metadata variables
    int line_number = 1;
    char* function_name = NULL;
    char* function_signature = NULL;
    
    // Read each line of the file
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        // Extract metadata from the line
        if (strstr(line, "// function")) {
            char* function_start = strstr(line, "// function");
            char* function_end = strstr(line, "// ");
            if (function_end!= NULL) {
                function_name = strdup(function_start + 9);
                function_signature = strdup(function_end + 9);
            }
        }
        
        // Print metadata to the console
        if (function_name!= NULL) {
            printf("Line: %d\nFunction: %s\nSignature: %s\n", line_number, function_name, function_signature);
        }
        
        // Increment line number
        line_number++;
    }
    
    // Close the file
    fclose(file);
}

int main() {
    // Extract metadata from a sample source code file
    extract_metadata("sample.c");
    
    return 0;
}