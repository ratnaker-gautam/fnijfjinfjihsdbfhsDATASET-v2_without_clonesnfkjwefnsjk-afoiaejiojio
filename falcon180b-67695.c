//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024 * 100) // 100MB

typedef struct {
    char *name;
    unsigned char *data;
    size_t size;
} file_t;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    file_t file = {0};

    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        printf("Error: Could not open file '%s'.\n", filename);
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    file.size = ftell(fp);
    rewind(fp);

    if (file.size > MAX_FILE_SIZE) {
        printf("Error: File is too large (%zu bytes).\n", file.size);
        fclose(fp);
        return 1;
    }

    file.data = malloc(file.size);
    if (!file.data) {
        printf("Error: Could not allocate memory.\n");
        fclose(fp);
        return 1;
    }

    size_t bytes_read = fread(file.data, 1, file.size, fp);
    if (bytes_read!= file.size) {
        printf("Error: Could not read entire file.\n");
        free(file.data);
        fclose(fp);
        return 1;
    }

    fclose(fp);

    char *virus_signature = "EICAR-STANDARD-ANTIVIRUS-TEST-FILE!";
    size_t signature_size = strlen(virus_signature);

    for (size_t i = 0; i < file.size - signature_size; i++) {
        if (memcmp(file.data + i, virus_signature, signature_size) == 0) {
            printf("Virus detected in file '%s'.\n", filename);
            free(file.data);
            return 1;
        }
    }

    printf("No virus detected in file '%s'.\n", filename);
    free(file.data);
    return 0;
}