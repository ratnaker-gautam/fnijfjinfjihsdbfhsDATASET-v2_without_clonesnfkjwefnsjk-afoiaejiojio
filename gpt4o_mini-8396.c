//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 256

// Function prototypes
unsigned int calculate_checksum(const char *data);
void display_checksum(const char *filename);

int main(int argc, char *argv[]) {
    // Post-apocalyptic header
    printf("=== Post-Apocalyptic Checksum Calculator ===\n");
    printf("In a world ravaged by cryptographic chaos, your only weapon is the checksum...\n");

    if(argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Display the checksum of the provided file
    display_checksum(argv[1]);

    printf("=== End of Calculation ===\n");
    return EXIT_SUCCESS;
}

// Function to calculate checksum using simple additive method
unsigned int calculate_checksum(const char *data) {
    unsigned int checksum = 0;

    for(size_t i = 0; i < strlen(data); i++) {
        checksum += data[i];
        // Overflow simulation in post-apocalyptic world
        if(checksum > 255) {
            checksum %= 256;
        }
    }

    return checksum;
}

// Function for reading data from file and calculating checksum
void display_checksum(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s. The wastelands hold no secrets for you today.\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[MAX_INPUT_SIZE];
    unsigned int total_checksum = 0;
    int line_count = 0;

    printf("Calculating the checksum of the file: %s\n", filename);
    while(fgets(line, sizeof(line), file)) {
        line_count++;
        unsigned int line_checksum = calculate_checksum(line);
        total_checksum ^= line_checksum; // Combine using XOR
        printf("Line %d: Checksum = %u\n", line_count, line_checksum);
    }

    fclose(file);

    // Final checksum
    printf("Total Checksum for the file: %u\n", total_checksum);
    if(total_checksum == 0) {
        printf("Beware: This file is empty, a dangerous trap in the wasteland!\n");
    } else {
        printf("Checksum verified, the anomaly is contained...\n");
    }
}