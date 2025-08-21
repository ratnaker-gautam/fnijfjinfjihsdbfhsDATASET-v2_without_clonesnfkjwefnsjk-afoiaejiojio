//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

// Function to calculate the checksum of a given string
int calculateChecksum(char *data) {
    int sum = 0;
    int len = strlen(data);

    // Iterate through each character of the string
    for (int i = 0; i < len; i++) {
        // Add the ASCII value of the character to the sum
        sum += data[i];
    }

    // Return the checksum value
    return sum;
}

// Function to validate the checksum of a given string
int validateChecksum(char *data, int checksum) {
    int sum = 0;
    int len = strlen(data);

    // Iterate through each character of the string
    for (int i = 0; i < len; i++) {
        // Add the ASCII value of the character to the sum
        sum += data[i];
    }

    // Compare the calculated checksum with the given checksum
    if (sum == checksum) {
        return 1;
    } else {
        return 0;
    }
}

// Example usage of the checksum calculator
int main() {
    char data[] = "Hello, world! ";
    int checksum = calculateChecksum(data);
    printf("Checksum: %d\n", checksum);

    int valid = validateChecksum(data, checksum);
    if (valid == 1) {
        printf("Checksum is valid.\n");
    } else {
        printf("Checksum is invalid.\n");
    }

    return 0;
}