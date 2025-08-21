//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB
#define VIRUS_SIG "X5O!P%@AP[4\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"

int is_virus(FILE *file) {
    char buffer[64];
    int found = 0;

    while (fread(buffer, 1, sizeof(buffer), file) > 0) {
        for (int i = 0; i < strlen(VIRUS_SIG); i++) {
            if (tolower(buffer[i])!= tolower(VIRUS_SIG[i])) {
                break;
            }
            found++;
        }

        if (found == strlen(VIRUS_SIG)) {
            return 1;
        }
        found = 0;
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: could not open file '%s'.\n", argv[1]);
        return 1;
    }

    if (is_virus(file)) {
        printf("Virus detected in file '%s'.\n", argv[1]);
    } else {
        printf("No virus found in file '%s'.\n", argv[1]);
    }

    fclose(file);
    return 0;
}