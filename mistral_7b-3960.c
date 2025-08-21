//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024
#define FILE_MODE 0644

typedef struct {
    int error_code;
    char message[100];
} error_t;

void custom_error(int error_code, char *file, int line) {
    error_t err;
    err.error_code = error_code;
    sprintf(err.message, "%s:%d: error %d: ", file, line, error_code);
    fputs(err.message, stderr);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        custom_error(1, __FILE__, __LINE__);
        putchar('\n');
        putchar('Usage: ./recover input_file output_file\n');
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (!input_file) {
        custom_error(2, __FILE__, __LINE__);
        putchar('\n');
        putchar('Error opening input file.\n');
        return 1;
    }

    int input_file_size;
    fseek(input_file, 0, SEEK_END);
    input_file_size = ftell(input_file);
    rewind(input_file);

    FILE *output_file = fopen(argv[2], "wb");
    if (!output_file) {
        fclose(input_file);
        custom_error(3, __FILE__, __LINE__);
        putchar('\n');
        putchar('Error creating output file.\n');
        return 1;
    }

    char buffer[BUFFER_SIZE];
    int bytes_read;
    while ((bytes_read = fread(buffer, sizeof(char), BUFFER_SIZE, input_file)) > 0) {
        fwrite(buffer, sizeof(char), bytes_read, output_file);
    }

    if (ferror(input_file)) {
        fclose(output_file);
        fclose(input_file);
        custom_error(4, __FILE__, __LINE__);
        putchar('\n');
        putchar('Error reading from input file.\n');
        return 1;
    }

    fclose(input_file);
    fclose(output_file);

    chmod(argv[2], FILE_MODE);

    printf("Data recovery successful.\n");
    return 0;
}