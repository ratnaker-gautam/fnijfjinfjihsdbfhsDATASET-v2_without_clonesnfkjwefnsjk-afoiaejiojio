//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1024 * 1024 * 10 // 10 MB
#define VIRUS_SIGNATURE "EICAR-STANDARD-ANTIVIRUS-TEST-FILE!"

int is_virus(char *file_content, size_t file_size) {
    if (file_size >= strlen(VIRUS_SIGNATURE) &&
        strcmp(file_content + file_size - strlen(VIRUS_SIGNATURE), VIRUS_SIGNATURE) == 0) {
        return 1;
    }
    return 0;
}

void scan_file(char *file_path) {
    FILE *file;
    char *file_content = NULL;
    size_t file_size = 0;

    file = fopen(file_path, "rb");
    if (!file) {
        printf("Error: Could not open file '%s'\n", file_path);
        return;
    }

    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    if (file_size > MAX_FILE_SIZE) {
        printf("Warning: File '%s' is too large to scan (%zu bytes).\n", file_path, file_size);
        fclose(file);
        return;
    }

    rewind(file);
    file_content = malloc(file_size + 1);
    if (!file_content) {
        printf("Error: Out of memory.\n");
        fclose(file);
        return;
    }

    fread(file_content, file_size, 1, file);
    file_content[file_size] = '\0';

    if (is_virus(file_content, file_size)) {
        printf("Virus detected in file '%s'.\n", file_path);
    } else {
        printf("File '%s' is clean.\n", file_path);
    }

    free(file_content);
    fclose(file);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    scan_file(argv[1]);

    return 0;
}