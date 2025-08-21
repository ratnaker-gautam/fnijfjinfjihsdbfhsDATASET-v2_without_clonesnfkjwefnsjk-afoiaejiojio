//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024) // 1MB

typedef struct {
    char *name;
    unsigned char *data;
    size_t size;
} File;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    File file = {0};
    file.name = argv[1];

    FILE *fp = fopen(file.name, "rb");
    if (!fp) {
        printf("Error: could not open file '%s'\n", file.name);
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    file.size = ftell(fp);
    rewind(fp);

    if (file.size > MAX_FILE_SIZE) {
        printf("Error: file is too large (%zu bytes)\n", file.size);
        fclose(fp);
        return 1;
    }

    file.data = malloc(file.size);
    if (!file.data) {
        printf("Error: could not allocate memory for file data\n");
        fclose(fp);
        return 1;
    }

    size_t bytes_read = fread(file.data, 1, file.size, fp);
    if (bytes_read!= file.size) {
        printf("Error: could not read entire file\n");
        free(file.data);
        fclose(fp);
        return 1;
    }

    fclose(fp);

    // Scan the file for viruses
    unsigned char *virus_signature = (unsigned char *) "EICAR-STANDARD-ANTIVIRUS-TEST-FILE!";
    size_t virus_signature_size = strlen((char *) virus_signature);

    for (size_t i = 0; i < file.size; i++) {
        if (memcmp(file.data + i, virus_signature, virus_signature_size) == 0) {
            printf("Virus detected in file '%s'\n", file.name);
            free(file.data);
            return 1;
        }
    }

    printf("File '%s' is clean\n", file.name);
    free(file.data);
    return 0;
}