//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 100000
#define VIRUS_SIGNATURE "X5O!P%@AP[4\\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"
#define VIRUS_SIGNATURE_SIZE 68

int is_virus(char *file_data, size_t file_size) {
    char *signature = VIRUS_SIGNATURE;
    size_t signature_size = strlen(signature);
    char *p = file_data;
    while (file_size >= signature_size) {
        if (memcmp(p, signature, signature_size) == 0) {
            return 1;
        }
        p++;
        file_size--;
    }
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    if (file_size == -1) {
        printf("Error: Could not determine file size\n");
        fclose(fp);
        return 1;
    }

    if (file_size > MAX_FILE_SIZE) {
        printf("Error: File is too large (%ld bytes)\n", file_size);
        fclose(fp);
        return 1;
    }

    char *file_data = malloc(file_size + 1);
    if (file_data == NULL) {
        printf("Error: Could not allocate memory\n");
        fclose(fp);
        return 1;
    }

    fseek(fp, 0, SEEK_SET);
    size_t bytes_read = fread(file_data, 1, file_size, fp);
    if (bytes_read!= file_size) {
        printf("Error: Could not read file\n");
        free(file_data);
        fclose(fp);
        return 1;
    }

    file_data[file_size] = '\0';
    int is_infected = is_virus(file_data, file_size);

    if (is_infected) {
        printf("File is infected with a virus\n");
    } else {
        printf("File is clean\n");
    }

    free(file_data);
    fclose(fp);
    return 0;
}