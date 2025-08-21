//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024*1024*10)
#define VIRUS_SIGNATURE "eicar.com"

int is_infected(const char* file_content, size_t file_size) {
    const char* virus_signature = VIRUS_SIGNATURE;
    size_t virus_signature_size = strlen(virus_signature);

    if (file_size < virus_signature_size) {
        return 0;
    }

    return!memcmp(file_content, virus_signature, virus_signature_size);
}

void scan_file(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("Error: could not open file '%s'\n", filename);
        return;
    }

    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);
    if (file_size > MAX_FILE_SIZE) {
        printf("Error: file '%s' is too large (%zu bytes)\n", filename, file_size);
        fclose(file);
        return;
    }

    rewind(file);
    char* file_content = malloc(file_size + 1);
    if (!file_content) {
        printf("Error: out of memory\n");
        fclose(file);
        return;
    }

    size_t bytes_read = fread(file_content, 1, file_size, file);
    if (bytes_read!= file_size) {
        printf("Error: could not read file '%s'\n", filename);
        free(file_content);
        fclose(file);
        return;
    }

    file_content[file_size] = '\0';

    if (is_infected(file_content, file_size)) {
        printf("Virus found in file '%s'\n", filename);
    } else {
        printf("No virus found in file '%s'\n", filename);
    }

    free(file_content);
    fclose(file);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    scan_file(argv[1]);
    return 0;
}