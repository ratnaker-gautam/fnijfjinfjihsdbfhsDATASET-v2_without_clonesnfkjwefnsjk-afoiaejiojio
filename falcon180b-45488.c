//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define VIRUS_SIGNATURE "X5O!P%@AP[4\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"
#define VIRUS_SIGNATURE_LEN 68

#define MAX_FILE_SIZE 1000000 // 1 MB
#define BUFFER_SIZE 4096

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: Cannot open file '%s'.\n", argv[1]);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    int file_size = 0;
    int virus_found = 0;

    while (fread(buffer, 1, BUFFER_SIZE, file) > 0) {
        file_size += BUFFER_SIZE;

        if (file_size > MAX_FILE_SIZE) {
            printf("Warning: File '%s' is too large. Scanning stopped.\n", argv[1]);
            break;
        }

        for (int i = 0; i < BUFFER_SIZE - VIRUS_SIGNATURE_LEN; i++) {
            if (memcmp(buffer + i, VIRUS_SIGNATURE, VIRUS_SIGNATURE_LEN) == 0) {
                printf("Virus found in file '%s' at offset %d.\n", argv[1], i);
                virus_found = 1;
                break;
            }
        }
    }

    fclose(file);

    if (!virus_found) {
        printf("File '%s' is clean.\n", argv[1]);
    }

    return 0;
}