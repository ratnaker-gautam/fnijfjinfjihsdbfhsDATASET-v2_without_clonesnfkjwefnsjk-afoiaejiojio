//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB

void print_usage() {
    printf("Usage:./antivirus <filename>\n");
}

int is_virus(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        return 0;
    }

    char buffer[4096];
    int virus_found = 0;

    while (fread(buffer, sizeof(char), sizeof(buffer), file) > 0) {
        for (int i = 0; i < strlen(buffer); i++) {
            if (buffer[i] == 0xE8) { // Check for virus signature
                virus_found = 1;
                break;
            }
        }
    }

    fclose(file);
    return virus_found;
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        print_usage();
        return 1;
    }

    const char* filename = argv[1];
    int file_size = 0;

    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("Error: Could not open file '%s'\n", filename);
        return 1;
    }

    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (file_size > MAX_FILE_SIZE) {
        printf("Error: File '%s' is too large (%d bytes)\n", filename, file_size);
        fclose(file);
        return 1;
    }

    char buffer[file_size];
    if (fread(buffer, sizeof(char), file_size, file)!= file_size) {
        printf("Error: Could not read file '%s'\n", filename);
        fclose(file);
        return 1;
    }

    int virus_found = is_virus(filename);

    if (virus_found) {
        printf("Virus found in file '%s'\n", filename);
    } else {
        printf("No virus found in file '%s'\n", filename);
    }

    fclose(file);
    return 0;
}