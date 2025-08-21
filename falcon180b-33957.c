//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) //10MB
#define VIRUS_SIGNATURE "This is a virus!!!"

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        printf("Error: Unable to open file '%s'\n", argv[1]);
        return 1;
    }

    char *buffer = malloc(MAX_FILE_SIZE);
    if (!buffer) {
        printf("Error: Unable to allocate memory\n");
        fclose(file);
        return 1;
    }

    size_t bytes_read = fread(buffer, 1, MAX_FILE_SIZE, file);
    if (bytes_read == 0) {
        printf("Error: Unable to read file '%s'\n", argv[1]);
        free(buffer);
        fclose(file);
        return 1;
    }

    if (bytes_read >= MAX_FILE_SIZE) {
        printf("Error: File '%s' is too large\n", argv[1]);
        free(buffer);
        fclose(file);
        return 1;
    }

    buffer[bytes_read] = '\0';
    char *virus_found = strstr(buffer, VIRUS_SIGNATURE);

    if (virus_found) {
        printf("Virus found in file '%s'\n", argv[1]);
    } else {
        printf("No virus found in file '%s'\n", argv[1]);
    }

    free(buffer);
    fclose(file);
    return 0;
}