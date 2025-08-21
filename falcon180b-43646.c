//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (10*1024*1024) // 10 MB
#define VIRUS_SIGNATURES_COUNT 3

// Virus signatures database
char *virus_signatures[VIRUS_SIGNATURES_COUNT] = {
    "EICAR-AV-Test-File", // EICAR test virus
    "X5O!P%@AP[4\\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*", // EICAR test virus (commented)
    "This is not a virus" // Not a virus
};

// Scans a file for viruses
int scan_file(const char *filename) {
    FILE *file;
    char buffer[1024];
    size_t bytes_read;
    int virus_found = 0;

    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        return 1;
    }

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (int i = 0; i < VIRUS_SIGNATURES_COUNT; i++) {
            char *signature = virus_signatures[i];
            size_t signature_length = strlen(signature);

            for (int j = 0; j <= bytes_read - signature_length; j++) {
                if (memcmp(buffer + j, signature, signature_length) == 0) {
                    printf("Virus found: %s\n", signature);
                    virus_found = 1;
                    break;
                }
            }
        }

        if (virus_found) {
            break;
        }
    }

    fclose(file);
    return virus_found;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    int virus_found = scan_file(argv[1]);

    if (virus_found) {
        printf("Virus found in file '%s'\n", argv[1]);
    } else {
        printf("No virus found in file '%s'\n", argv[1]);
    }

    return virus_found;
}