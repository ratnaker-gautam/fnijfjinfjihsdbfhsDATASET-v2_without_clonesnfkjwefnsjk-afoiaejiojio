//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1000000 // Maximum file size to scan (1 MB)
#define VIRUS_SIGNATURE "This is a virus!" // Signature of the virus to detect

int is_virus(char *buffer, int buffer_size) {
    int i;
    for (i = 0; i < buffer_size; i++) {
        if (strncmp(buffer + i, VIRUS_SIGNATURE, strlen(VIRUS_SIGNATURE)) == 0) {
            return 1; // Virus found
        }
    }
    return 0; // No virus found
}

void scan_file(FILE *file, int *num_viruses) {
    char buffer[MAX_FILE_SIZE];
    int buffer_size = 0;
    int line_number = 1;

    while (fgets(buffer + buffer_size, MAX_FILE_SIZE - buffer_size, file)!= NULL) {
        buffer_size += strlen(buffer + buffer_size);
        if (is_virus(buffer, buffer_size)) {
            (*num_viruses)++;
            printf("Virus found in line %d:\n%s\n", line_number, buffer);
        }
        buffer_size = 0;
        line_number++;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    int num_viruses = 0;
    scan_file(file, &num_viruses);

    if (num_viruses > 0) {
        printf("%d viruses found.\n", num_viruses);
    } else {
        printf("No viruses found.\n");
    }

    fclose(file);
    return 0;
}