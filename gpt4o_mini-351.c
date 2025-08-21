//GPT-4o-mini DATASET v1.0 Category: File Encryptor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

void encrypt_line(char *line, int shift);
void read_file(const char *filename, int shift);
void write_file(const char *filename, const char *data);
void process_file(const char *input_file, const char *output_file, int shift);

int main() {
    char input_file[100];
    char output_file[100];
    int shift;

    printf("Enter the input file name: ");
    scanf("%s", input_file);
    
    printf("Enter the output file name: ");
    scanf("%s", output_file);
    
    printf("Enter shift value for encryption: ");
    scanf("%d", &shift);

    process_file(input_file, output_file, shift);

    printf("Encryption complete! Encrypted data written to %s\n", output_file);
    return 0;
}

void process_file(const char *input_file, const char *output_file, int shift) {
    FILE *file = fopen(input_file, "r");
    if (!file) {
        perror("Unable to open input file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    char encrypted_data[MAX_LINE_LENGTH * 100] = ""; // Buffer for encrypted output
    
    while (fgets(line, sizeof(line), file)) {
        encrypt_line(line, shift);
        strcat(encrypted_data, line);
    }
    
    fclose(file);

    write_file(output_file, encrypted_data);
}

void encrypt_line(char *line, int shift) {
    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] >= 'a' && line[i] <= 'z') {
            line[i] = (line[i] - 'a' + shift) % 26 + 'a';
        } else if (line[i] >= 'A' && line[i] <= 'Z') {
            line[i] = (line[i] - 'A' + shift) % 26 + 'A';
        }
        // Non-alphabet characters remain unchanged
    }
}

void write_file(const char *filename, const char *data) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Unable to open output file");
        exit(EXIT_FAILURE);
    }

    fputs(data, file);
    fclose(file);
}