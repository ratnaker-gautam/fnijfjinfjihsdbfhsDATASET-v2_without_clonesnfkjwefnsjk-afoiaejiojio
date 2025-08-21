//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024
#define NODE_COUNT 4

// Function to calculate the checksum of a block of data
unsigned int checksum(char* data, int size) {
    unsigned int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += data[i];
    }
    return sum;
}

// Function to split the data into blocks and calculate the checksum of each block
void calculate_checksum(char* data, int size, unsigned int* checksums) {
    int block_size = size / NODE_COUNT;
    for (int i = 0; i < NODE_COUNT; i++) {
        char* block_data = data + i * block_size;
        checksums[i] = checksum(block_data, block_size);
    }
}

// Function to merge the checksums from all nodes
unsigned int merge_checksums(unsigned int* checksums, int size) {
    unsigned int merged_checksum = 0;
    for (int i = 0; i < size; i++) {
        merged_checksum += checksums[i];
    }
    return merged_checksum;
}

// Main function to run the program
int main() {
    char* data = "This is a sample data to calculate checksum";
    int size = strlen(data);

    // Initialize the checksums for each node
    unsigned int checksums[NODE_COUNT];
    for (int i = 0; i < NODE_COUNT; i++) {
        checksums[i] = 0;
    }

    // Calculate the checksums for each node
    calculate_checksum(data, size, checksums);

    // Merge the checksums from all nodes
    unsigned int merged_checksum = merge_checksums(checksums, NODE_COUNT);

    // Print the merged checksum
    printf("Merged checksum: %u\n", merged_checksum);

    return 0;
}