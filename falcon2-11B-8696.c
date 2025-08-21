//Falcon2-11B DATASET v1.0 Category: Data recovery tool ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to search for a specific data pattern in a file
int searchPattern(FILE *file, char *pattern) {
    int result = 0;
    char buffer[100];
    int bytesRead = fread(buffer, 1, sizeof(buffer), file);

    while (bytesRead > 0) {
        int patternLength = strlen(pattern);
        int bufferLength = strlen(buffer);

        if (patternLength > bufferLength) {
            break;
        }

        if (strncmp(pattern, buffer, patternLength) == 0) {
            result = 1;
            break;
        }

        bytesRead = fread(buffer, 1, sizeof(buffer), file);
    }

    return result;
}

// Function to recover data from a file
void recoverData(FILE *file, char *pattern) {
    int result = searchPattern(file, pattern);

    if (result == 1) {
        char buffer[100];
        int bytesRead = fread(buffer, 1, sizeof(buffer), file);

        while (bytesRead > 0) {
            printf("%s", buffer);
            bytesRead = fread(buffer, 1, sizeof(buffer), file);
        }
    } else {
        printf("Data pattern not found.\n");
    }
}

int main() {
    FILE *file = fopen("data.txt", "rb");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char pattern[100];
    printf("Enter data pattern to search for: ");
    fgets(pattern, sizeof(pattern), stdin);

    // Remove newline character from input
    pattern[strcspn(pattern, "\n")] = '\0';

    recoverData(file, pattern);

    fclose(file);
    return 0;
}