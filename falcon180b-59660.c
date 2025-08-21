//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024*1024*10) // 10 MB
#define VIRUS_SIGNATURE "ThisIsAVirus"
#define VIRUS_SIGNATURE_LENGTH (sizeof(VIRUS_SIGNATURE) - 1)

int is_infected(const char* file_content, size_t file_size) {
    const char* virus_signature = VIRUS_SIGNATURE;
    size_t virus_signature_length = VIRUS_SIGNATURE_LENGTH;

    while (file_size >= virus_signature_length) {
        if (memcmp(file_content, virus_signature, virus_signature_length) == 0) {
            return 1; // infected
        }
        file_content += virus_signature_length;
        file_size -= virus_signature_length;
    }

    return 0; // not infected
}

int main() {
    FILE* file = fopen("example.txt", "rb");
    if (file == NULL) {
        printf("Failed to open file.\n");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    if (file_size <= 0 || file_size > MAX_FILE_SIZE) {
        printf("Invalid file size.\n");
        fclose(file);
        return 1;
    }

    rewind(file);
    char* file_content = malloc(file_size + 1);
    if (file_content == NULL) {
        printf("Failed to allocate memory.\n");
        fclose(file);
        return 1;
    }

    size_t bytes_read = fread(file_content, 1, file_size, file);
    if (bytes_read!= file_size) {
        printf("Failed to read file.\n");
        free(file_content);
        fclose(file);
        return 1;
    }

    int is_infected_result = is_infected(file_content, file_size);
    if (is_infected_result) {
        printf("File is infected with a virus.\n");
    } else {
        printf("File is clean.\n");
    }

    free(file_content);
    fclose(file);
    return 0;
}