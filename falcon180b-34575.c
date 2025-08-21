//Falcon-180B DATASET v1.0 Category: File Backup System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

// Function to read a file and store its contents in a string
void read_file(FILE *file, char *buffer) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        strcat(buffer, line);
    }
}

// Function to write a string to a file
void write_file(FILE *file, const char *buffer) {
    fprintf(file, "%s", buffer);
}

// Function to backup a file
void backup_file(const char *filename) {
    char backup_filename[strlen(filename) + 5];
    strcpy(backup_filename, filename);
    strcat(backup_filename, ".bak");

    FILE *backup_file = fopen(backup_filename, "w");
    if (backup_file == NULL) {
        printf("Error: Failed to create backup file\n");
        return;
    }

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Failed to open file for reading\n");
        fclose(backup_file);
        remove(backup_filename);
        return;
    }

    char buffer[MAX_LINE_LENGTH];
    read_file(file, buffer);
    write_file(backup_file, buffer);

    fclose(file);
    fclose(backup_file);

    printf("Backup created: %s\n", backup_filename);
}

int main() {
    backup_file("example.txt");
    return 0;
}