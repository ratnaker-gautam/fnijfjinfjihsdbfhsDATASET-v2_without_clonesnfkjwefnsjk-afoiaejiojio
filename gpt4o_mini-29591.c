//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define FILE_NAME "mystic_file.txt"

// Function prototypes
void writeMysticData(FILE *file);
void readMysticData(FILE *file);
void createReverseFile();

int main() {
    FILE *file;

    // Open the mystical file for writing
    file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing!\n");
        return EXIT_FAILURE;
    }
    
    // Write mystical data to the file
    writeMysticData(file);
    fclose(file);
    
    // Read and display mystical data
    file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for reading!\n");
        return EXIT_FAILURE;
    }
    
    readMysticData(file);
    fclose(file);
    
    // Create a file with reversed data
    createReverseFile();
    
    return EXIT_SUCCESS;
}

// Function to write mystical data to a file
void writeMysticData(FILE *file) {
    char *mysticLines[] = {
        "In a world where shadows dance,",
        "And whispers of the night romance,",
        "Colors blend in surreal patterns,",
        "Time flows like ethereal waters.",
        "Each word weaves a spell of lore,",
        "Unlocking dreams behind every door.",
        "Dance with the cosmos, twirl with the stars,",
        "Radiate magic, let go of your scars."
    };

    for (int i = 0; i < sizeof(mysticLines) / sizeof(mysticLines[0]); i++) {
        fprintf(file, "%s\n", mysticLines[i]);
    }
    printf("Mystic data written to '%s'\n", FILE_NAME);
}

// Function to read and display mystical data from a file
void readMysticData(FILE *file) {
    char line[MAX_LINE_LENGTH];

    printf("Reading mystical data from '%s':\n", FILE_NAME);
    while (fgets(line, sizeof(line), file) != NULL) {
        // Remove the newline character
        line[strcspn(line, "\n")] = '\0';
        printf("    %s\n", line);
    }
}

// Function to create a reversed file of mystical data
void createReverseFile() {
    FILE *originalFile = fopen(FILE_NAME, "r");
    FILE *reverseFile = fopen("reversed_mystic_file.txt", "w");

    if (originalFile == NULL) {
        fprintf(stderr, "Error opening original file for reading!\n");
        return;
    }
    if (reverseFile == NULL) {
        fprintf(stderr, "Error opening reverse file for writing!\n");
        fclose(originalFile);
        return;
    }

    char *lines[100];
    int count = 0;

    // Read lines into array
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), originalFile) != NULL) {
        lines[count] = strdup(line);  // Duplicate string
        count++;
    }
    
    // Write lines in reverse order to the new file
    for (int i = count - 1; i >= 0; i--) {
        fprintf(reverseFile, "%s", lines[i]);
        free(lines[i]);  // Free the duplicated string
    }

    printf("Reversed data written to 'reversed_mystic_file.txt'\n");

    fclose(originalFile);
    fclose(reverseFile);
}