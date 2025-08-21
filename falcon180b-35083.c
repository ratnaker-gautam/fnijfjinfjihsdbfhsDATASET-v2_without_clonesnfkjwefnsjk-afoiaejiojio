//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (10 * 1024 * 1024) // 10 MB
#define VIRUS_SIGNATURE "POSTAPOCALYPTICVIRUS"

int is_infected(char *buffer) {
    int i;
    for (i = 0; i < strlen(VIRUS_SIGNATURE) && i < strlen(buffer); i++) {
        if (tolower(buffer[i])!= tolower(VIRUS_SIGNATURE[i])) {
            return 0;
        }
    }
    return 1;
}

void scan_file(char *filename) {
    FILE *file;
    char buffer[MAX_FILE_SIZE];
    int bytes_read;
    int infected = 0;

    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", filename);
        return;
    }

    while ((bytes_read = fread(buffer, 1, MAX_FILE_SIZE, file)) > 0) {
        infected |= is_infected(buffer);
        if (infected) {
            printf("Virus detected in file '%s'.\n", filename);
            break;
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    scan_file(argv[1]);

    return 0;
}