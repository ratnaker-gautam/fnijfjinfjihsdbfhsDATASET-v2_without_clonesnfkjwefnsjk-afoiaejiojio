//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/*
 * Function declarations
 */
void print_usage(char *prog_name);
void print_header(char *filename);
void print_recovered_data(void *data, size_t size);

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        print_usage(argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *file = fopen(filename, "rb");

    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return 1;
    }

    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    void *data = malloc(file_size);

    if (data == NULL) {
        printf("Error: Could not allocate memory for file %s\n", filename);
        fclose(file);
        return 1;
    }

    size_t bytes_read = fread(data, 1, file_size, file);

    if (bytes_read!= file_size) {
        printf("Error: Could not read entire file %s\n", filename);
        free(data);
        fclose(file);
        return 1;
    }

    fclose(file);

    print_header(filename);
    print_recovered_data(data, bytes_read);

    free(data);

    return 0;
}

void print_usage(char *prog_name) {
    printf("Usage: %s <filename>\n", prog_name);
}

void print_header(char *filename) {
    printf("File: %s\n", filename);
}

void print_recovered_data(void *data, size_t size) {
    printf("Recovered data:\n");
    for (int i = 0; i < size; i++) {
        printf("%02x ", ((uint8_t *)data)[i]);
    }
    printf("\n");
}