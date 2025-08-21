//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000 // Maximum file size to scan in bytes
#define VIRUS_SIGNATURE "X5O!P%@AP[4\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"
#define VIRUS_SIGNATURE_LENGTH 68 // Length of virus signature

void read_file(FILE *file, char *buffer) {
    fseek(file, 0L, SEEK_SET);
    fread(buffer, 1, MAX_FILE_SIZE, file);
}

int is_virus(char *buffer) {
    char *virus_signature = VIRUS_SIGNATURE;
    int i = 0;

    while (i < MAX_FILE_SIZE && buffer[i]!= '\0') {
        if (strncmp(&buffer[i], virus_signature, VIRUS_SIGNATURE_LENGTH) == 0) {
            return 1;
        }
        i++;
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char *buffer = malloc(MAX_FILE_SIZE);

    if (buffer == NULL) {
        printf("Error: Could not allocate memory.\n");
        fclose(file);
        return 1;
    }

    read_file(file, buffer);

    if (is_virus(buffer)) {
        printf("Virus detected!\n");
    } else {
        printf("No virus detected.\n");
    }

    free(buffer);
    fclose(file);

    return 0;
}