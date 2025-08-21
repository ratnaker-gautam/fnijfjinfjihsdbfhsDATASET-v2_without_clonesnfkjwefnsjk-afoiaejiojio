//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_FILE_NAME_LENGTH 100

// Function to calculate the checksum of a file
unsigned int calculate_checksum(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    unsigned int checksum = 0;
    char line[MAX_LINE_LENGTH];
    int line_count = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int i;
        for (i = 0; i < strlen(line); i++) {
            if (isprint(line[i])) {
                checksum += line[i];
            }
        }
        line_count++;
    }

    fclose(file);

    return checksum % 256;
}

// Function to display the checksum of a file
void display_checksum(const char* filename, unsigned int checksum) {
    printf("Checksum of file %s is %02X\n", filename, checksum);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    const char* filename = argv[1];
    unsigned int checksum = calculate_checksum(filename);
    display_checksum(filename, checksum);

    return 0;
}