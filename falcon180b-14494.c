//Falcon-180B DATASET v1.0 Category: Text processing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000

int main() {
    FILE *file;
    char filename[MAX_LINE_LENGTH];
    char line[MAX_LINE_LENGTH];
    int line_number = 0;

    printf("Enter filename: ");
    fgets(filename, MAX_LINE_LENGTH, stdin);

    // Remove newline character from input
    filename[strcspn(filename, "\n")] = '\0';

    file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Count number of lines in file
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_number++;
    }

    // Rewind file to beginning
    rewind(file);

    // Process each line of file
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        // Reverse the string
        int i = 0;
        int j = strlen(line) - 1;
        while (i < j) {
            char temp = line[i];
            line[i] = line[j];
            line[j] = temp;
            i++;
            j--;
        }

        // Convert to uppercase
        for (int k = 0; line[k]!= '\0'; k++) {
            line[k] = toupper(line[k]);
        }

        // Add line number
        printf("%d: %s\n", line_number, line);
        line_number++;
    }

    fclose(file);

    return 0;
}