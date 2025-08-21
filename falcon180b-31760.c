//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
int is_valid_file(const char *filename);
int is_valid_extension(const char *filename);
void scan_file(const char *filename);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    char *file_path = argv[1];
    if (!is_valid_file(file_path)) {
        printf("Invalid file path.\n");
        return 1;
    }

    scan_file(file_path);

    return 0;
}

int is_valid_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return 0;
    }
    fclose(file);
    return 1;
}

int is_valid_extension(const char *filename) {
    char *ext = strrchr(filename, '.');
    if (ext == NULL) {
        return 0;
    }
    if (strcmp(ext, ".exe") == 0 || strcmp(ext, ".dll") == 0 || strcmp(ext, ".sys") == 0) {
        return 1;
    }
    return 0;
}

void scan_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        return;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        char *line = strtok(buffer, "\n");
        while (line!= NULL) {
            char *token = strtok(line, " ");
            while (token!= NULL) {
                if (isdigit(token[0])) {
                    printf("Suspicious code found in file: %s\n", filename);
                    printf("Line: %s\n", line);
                    fclose(file);
                    return;
                }
                token = strtok(NULL, " ");
            }
            line = strtok(NULL, "\n");
        }
    }

    fclose(file);
}