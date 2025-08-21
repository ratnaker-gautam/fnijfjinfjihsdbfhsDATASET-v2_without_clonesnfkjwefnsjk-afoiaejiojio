//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to generate a random number between min and max
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to create a backup of a file
int backup_file(char *src_file, char *dest_file) {
    FILE *src, *dest;
    int ch;

    // Open the source file
    src = fopen(src_file, "r");
    if (src == NULL) {
        perror("Error opening source file");
        return -1;
    }

    // Open the destination file
    dest = fopen(dest_file, "w");
    if (dest == NULL) {
        perror("Error opening destination file");
        fclose(src);
        return -1;
    }

    // Copy the contents of the source file to the destination file
    while ((ch = fgetc(src)) != EOF) {
        fputc(ch, dest);
    }

    // Close the files
    fclose(src);
    fclose(dest);

    return 0;
}

// Main function
int main() {
    // Set the random seed
    srand(time(NULL));

    // Define the source and destination files
    char *src_file = "source.txt";
    char *dest_file = "backup.txt";

    // Create a backup of the source file
    if (backup_file(src_file, dest_file) == 0) {
        printf("Backup created successfully!\n");
    } else {
        printf("Error creating backup!\n");
    }

    return 0;
}