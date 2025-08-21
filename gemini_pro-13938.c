//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main() {
    FILE *fptr;
    char filename[256];
    char backup_filename[256];
    time_t t;
    struct tm *tm;
    char time_string[100];

    // Generate a random filename
    srand(time(NULL));
    for (int i = 0; i < 256; i++) {
        filename[i] = rand() % 26 + 'a';
    }
    filename[255] = '\0';

    // Generate a backup filename
    t = time(NULL);
    tm = localtime(&t);
    strftime(time_string, 100, "%Y-%m-%d_%H-%M-%S", tm);
    snprintf(backup_filename, 256, "%s_%s.bak", filename, time_string);

    // Open the file
    fptr = fopen(filename, "rb");
    if (!fptr) {
        printf("Error opening file %s", filename);
        return;
    }

    // Create a backup file
    fptr = fopen(backup_filename, "wb");
    if (!fptr) {
        printf("Error creating backup file %s", backup_filename);
        return;
    }

    // Copy the file
    int ch;
    while ((ch = fgetc(fptr)) != EOF) {
        fputc(ch, fptr);
    }

    // Close the files
    fclose(fptr);
    fclose(fptr);

    printf("File %s backed up to %s", filename, backup_filename);
}