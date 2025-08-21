//Falcon2-11B DATASET v1.0 Category: File Backup System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define MAX_FILE_SIZE 1000000

int main() {
    char file_name[100];
    FILE *input_file, *output_file;
    int file_size, bytes_read, bytes_written;

    // Prompt user for input file name
    printf("Enter the name of the file to be backed up: ");
    fgets(file_name, sizeof(file_name), stdin);

    // Open input file for reading
    input_file = fopen(file_name, "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Check input file size
    fseek(input_file, 0, SEEK_END);
    file_size = ftell(input_file);
    fseek(input_file, 0, SEEK_SET);

    // Create output file name
    sprintf(file_name, "%s.bak", file_name);

    // Open output file for writing
    output_file = fopen(file_name, "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    // Copy input file to output file
    while ((bytes_read = fread(output_file, 1, MAX_FILE_SIZE, input_file))!= 0) {
        bytes_written = fwrite(output_file, 1, bytes_read, output_file);
        if (bytes_written == 0) {
            printf("Error writing output file.\n");
            fclose(input_file);
            fclose(output_file);
            return 1;
        }
    }

    // Close input and output files
    fclose(input_file);
    fclose(output_file);

    printf("File %s backed up successfully.\n", file_name);

    return 0;
}