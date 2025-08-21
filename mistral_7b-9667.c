//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 80

int main(void) {
    FILE *fp;
    char buffer[MAX_LINE_LENGTH];

    // Open file in read-only mode
    fp = fopen("retro.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open file 'retro.txt'\n");
        return 1;
    }

    printf("\n=== Retro File Handling Program ===\n");
    printf("Reading data from file...\n");

    // Read data from file line by line
    while (fgets(buffer, MAX_LINE_LENGTH, fp) != NULL) {
        printf("%s", buffer);
    }

    // Close the file
    fclose(fp);

    // Open file in write-only mode
    fp = fopen("retro.txt", "w");
    if (fp == NULL) {
        printf("Error: Unable to open file 'retro.txt' for writing.\n");
        return 1;
    }

    printf("\nEnter some data to write to the file (type 'q' to quit):\n");

    char user_input[MAX_LINE_LENGTH];
    while (1) {
        fgets(user_input, MAX_LINE_LENGTH, stdin);

        if (strchr(user_input, 'q') != NULL) {
            break;
        }

        fputs(user_input, fp);
    }

    // Close the file
    fclose(fp);

    printf("\nData written to file successfully.\n");

    return 0;
}