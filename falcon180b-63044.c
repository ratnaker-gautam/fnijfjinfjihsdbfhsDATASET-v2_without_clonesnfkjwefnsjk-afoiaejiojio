//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10MB
#define VIRUS_SIGNATURE "X5O!P%@AP[4\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"
#define VIRUS_SIGNATURE_LEN strlen(VIRUS_SIGNATURE)

int is_virus(FILE *file) {
    char buffer[VIRUS_SIGNATURE_LEN + 1];
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&line, &len, file))!= -1) {
        if (read >= VIRUS_SIGNATURE_LEN &&
            memcmp(line, VIRUS_SIGNATURE, VIRUS_SIGNATURE_LEN) == 0) {
            free(line);
            return 1;
        }
        free(line);
        line = NULL;
        len = 0;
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
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    if (is_virus(file)) {
        printf("Virus detected in file: %s\n", argv[1]);
    } else {
        printf("File is clean: %s\n", argv[1]);
    }

    fclose(file);
    return 0;
}