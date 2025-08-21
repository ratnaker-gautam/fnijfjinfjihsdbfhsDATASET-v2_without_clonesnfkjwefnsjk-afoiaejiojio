//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILE_SIZE 1024
#define MAX_PASSWORD_LENGTH 20

int main() {
    // Puzzle: Find the hidden treasure!

    // File contains the map to the treasure
    char mapFile[] = "map.txt";
    char password[] = "treasure";

    // Open the map file
    FILE *mapFileHandle = fopen(mapFile, "r");
    if (mapFileHandle == NULL) {
        perror("Error opening map file");
        return 1;
    }

    // Read the map file
    char line[MAX_FILE_SIZE];
    while (fgets(line, MAX_FILE_SIZE, mapFileHandle) != NULL) {
        // Check if the line contains the password
        if (strstr(line, password) != NULL) {
            // Found the password! Now, decode the map
            char decodedLine[MAX_FILE_SIZE];
            decodeLine(line, decodedLine);

            // Print the decoded map
            printf("%s\n", decodedLine);

            // Break out of the loop
            break;
        }
    }

    // Close the map file
    fclose(mapFileHandle);

    return 0;
}

// Decode a line of the map
void decodeLine(char *line, char *decodedLine) {
    char *ptr = line;
    int i = 0;

    while (*ptr != '\0') {
        // Check if the character is a letter or digit
        if (isalnum(*ptr)) {
            decodedLine[i] = *ptr;
            i++;
        }

        // Move to the next character
        ptr++;
    }

    // Null-terminate the decoded line
    decodedLine[i] = '\0';
}