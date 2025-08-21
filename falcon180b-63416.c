//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000
#define VIRUS_SIGNATURE "VIRUS"

int is_infected(char* file_content) {
    int file_size = strlen(file_content);
    char* virus_signature = VIRUS_SIGNATURE;
    int virus_size = strlen(virus_signature);

    for (int i = 0; i <= file_size - virus_size; i++) {
        if (memcmp(file_content + i, virus_signature, virus_size) == 0) {
            return 1;
        }
    }

    return 0;
}

void scan_file(char* file_path) {
    FILE* file = fopen(file_path, "rb");
    if (file == NULL) {
        printf("Error opening file: %s\n", file_path);
        return;
    }

    char file_content[MAX_FILE_SIZE];
    int file_size = fread(file_content, sizeof(char), MAX_FILE_SIZE, file);
    fclose(file);

    if (is_infected(file_content)) {
        printf("File %s is infected with a virus!\n", file_path);
    } else {
        printf("File %s is clean.\n", file_path);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    char* file_path = argv[1];
    scan_file(file_path);

    return 0;
}