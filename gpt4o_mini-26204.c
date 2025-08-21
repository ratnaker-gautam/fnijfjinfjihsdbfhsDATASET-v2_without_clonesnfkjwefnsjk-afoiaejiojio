//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define HASH_SEED 0xA5A5A5A5

unsigned int calculate_checksum(const char *data) {
    unsigned int checksum = HASH_SEED;
    while (*data) {
        checksum += (unsigned char)(*data);
        data++;
    }
    return checksum;
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    unsigned int total_checksum = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        unsigned int line_checksum = calculate_checksum(line);
        total_checksum += line_checksum;
    }

    if (ferror(file)) {
        perror("Error reading file");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    fclose(file);
    printf("Total Checksum for file '%s': %u\n", filename, total_checksum);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; i++) {
        process_file(argv[i]);
    }

    return EXIT_SUCCESS;
}