//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024*1024*10)
#define VIRUS_SIGNATURE "ThisIsAVirus"
#define VIRUS_SIGNATURE_LENGTH strlen(VIRUS_SIGNATURE)

int is_infected(char *file_content, size_t file_size) {
    char *virus_signature = VIRUS_SIGNATURE;
    size_t virus_signature_length = VIRUS_SIGNATURE_LENGTH;

    while (file_size >= virus_signature_length) {
        if (memcmp(file_content, virus_signature, virus_signature_length) == 0) {
            return 1;
        }
        file_content += virus_signature_length;
        file_size -= virus_signature_length;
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
        printf("Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }

    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);
    if (file_size > MAX_FILE_SIZE) {
        printf("Error: File is too large (%zu bytes)\n", file_size);
        fclose(file);
        return 1;
    }

    rewind(file);
    char *file_content = malloc(file_size + 1);
    if (file_content == NULL) {
        printf("Error: Could not allocate memory\n");
        fclose(file);
        return 1;
    }

    size_t bytes_read = fread(file_content, 1, file_size, file);
    if (bytes_read!= file_size) {
        printf("Error: Could not read entire file\n");
        free(file_content);
        fclose(file);
        return 1;
    }

    file_content[file_size] = '\0';
    int is_infected_result = is_infected(file_content, file_size);

    if (is_infected_result) {
        printf("File is infected with a virus\n");
    } else {
        printf("File is clean\n");
    }

    free(file_content);
    fclose(file);

    return 0;
}