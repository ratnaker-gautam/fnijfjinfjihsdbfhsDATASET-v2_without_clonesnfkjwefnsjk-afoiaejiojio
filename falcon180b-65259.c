//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define VIRUS_SIGNATURE "virus123"
#define MAX_FILE_SIZE 1000000

int is_virus(FILE *file) {
    char buffer[1024];
    size_t bytes_read;
    char *signature = VIRUS_SIGNATURE;
    size_t signature_len = strlen(VIRUS_SIGNATURE);

    while ((bytes_read = fread(buffer, sizeof(char), sizeof(buffer), file)) > 0) {
        char *buffer_ptr = buffer;
        while (bytes_read > 0) {
            if (strncasecmp(buffer_ptr, signature, signature_len) == 0) {
                return 1;
            }
            buffer_ptr += signature_len;
            bytes_read -= signature_len;
        }
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    if (fseek(file, 0, SEEK_END)!= 0) {
        printf("Error: Could not get file size.\n");
        fclose(file);
        return 1;
    }

    long file_size = ftell(file);
    if (file_size > MAX_FILE_SIZE) {
        printf("Error: File is too large to scan.\n");
        fclose(file);
        return 1;
    }

    rewind(file);
    if (is_virus(file)) {
        printf("Virus detected in file '%s'.\n", argv[1]);
        fclose(file);
        return 1;
    }

    printf("File '%s' is clean.\n", argv[1]);
    fclose(file);
    return 0;
}