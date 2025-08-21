//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000 // Maximum file size to scan in bytes
#define VIRUS_SIGNATURE "X5O!P%@AP[4\PZX54(P^)7CC)7}$EICAR-STANDARD-ANTIVIRUS-TEST-FILE!$H+H*"
#define VIRUS_SIGNATURE_LENGTH 68 // Length of virus signature
#define BUFFER_SIZE 4096 // Buffer size for reading file

void print_usage(char *program_name) {
    printf("Usage: %s <file_path>\n", program_name);
}

int is_infected(char *file_content, int file_size) {
    int i, j;
    for (i = 0; i < file_size - VIRUS_SIGNATURE_LENGTH; i++) {
        for (j = 0; j < VIRUS_SIGNATURE_LENGTH; j++) {
            if (file_content[i + j]!= VIRUS_SIGNATURE[j]) {
                break;
            }
        }
        if (j == VIRUS_SIGNATURE_LENGTH) {
            return 1; // Virus found
        }
    }
    return 0; // No virus found
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        print_usage(argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    if (file_size <= 0 || file_size > MAX_FILE_SIZE) {
        printf("Error: File size is invalid\n");
        fclose(file);
        return 1;
    }

    char *file_content = malloc(file_size);
    if (file_content == NULL) {
        printf("Error: Could not allocate memory\n");
        fclose(file);
        return 1;
    }

    fseek(file, 0, SEEK_SET);
    size_t bytes_read = fread(file_content, 1, file_size, file);
    if (bytes_read!= file_size) {
        printf("Error: Could not read file\n");
        free(file_content);
        fclose(file);
        return 1;
    }

    int is_infected_result = is_infected(file_content, file_size);

    if (is_infected_result) {
        printf("Virus found!\n");
    } else {
        printf("No virus found.\n");
    }

    free(file_content);
    fclose(file);
    return 0;
}