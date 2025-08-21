//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define VIRUS_SIGNATURE "X5O!P%@AP[4\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"
#define FILE_BUFFER_SIZE 1024 // 1 KB buffer size

int is_virus(char* file_buffer, int file_size) {
    char* virus_signature = VIRUS_SIGNATURE;
    int virus_signature_size = strlen(virus_signature);
    int i;

    for (i = 0; i < file_size - virus_signature_size; i++) {
        if (!strncmp(file_buffer + i, virus_signature, virus_signature_size)) {
            return 1; // Virus found
        }
    }

    return 0; // No virus found
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char file_buffer[FILE_BUFFER_SIZE];
    int file_size = 0;
    int bytes_read;

    while ((bytes_read = fread(file_buffer, 1, FILE_BUFFER_SIZE, file)) > 0) {
        file_size += bytes_read;

        // Check for virus in each buffer read from file
        if (is_virus(file_buffer, file_size)) {
            printf("Virus found in file: %s\n", argv[1]);
            fclose(file);
            return 1;
        }
    }

    if (ferror(file)) {
        printf("Error reading file: %s\n", argv[1]);
        fclose(file);
        return 1;
    }

    fclose(file);
    printf("No virus found in file: %s\n", argv[1]);

    return 0;
}