//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1000000
#define VIRUS_SIGNATURE "I am a virus"

void scan_file(FILE *file, char *filename) {
    char buffer[1024];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        buffer[bytes_read] = '\0';

        if (strstr(buffer, VIRUS_SIGNATURE)) {
            printf("Virus found in file '%s'\n", filename);
            exit(1);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    char *filename = argv[1];
    size_t filesize = 0;

    while (fseek(file, 0, SEEK_END) == 0) {
        filesize = ftell(file);

        if (filesize > MAX_FILE_SIZE) {
            printf("Error: file '%s' is too large\n", filename);
            fclose(file);
            return 1;
        }

        fseek(file, 0, SEEK_SET);
        scan_file(file, filename);
    }

    fclose(file);
    printf("No viruses found in file '%s'\n", filename);
    return 0;
}