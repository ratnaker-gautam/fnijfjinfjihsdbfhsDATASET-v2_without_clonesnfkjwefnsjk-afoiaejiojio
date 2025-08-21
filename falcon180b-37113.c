//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

void generateChecksum(char *data, int size, char *checksum) {
    int i;
    int sum = 0;

    for (i = 0; i < size; i++) {
        sum += data[i];
    }

    sprintf(checksum, "%02X", sum);
}

int verifyChecksum(char *data, int size, char *checksum) {
    int i;
    int calculatedSum = 0;
    int checksumValue;

    sscanf(checksum, "%02X", &checksumValue);

    for (i = 0; i < size; i++) {
        calculatedSum += data[i];
    }

    if (calculatedSum == checksumValue) {
        return 1;
    }

    return 0;
}

int main() {
    char data[MAX_SIZE];
    char checksum[3];

    printf("Enter data to calculate checksum (max %d characters): ", MAX_SIZE);
    fgets(data, MAX_SIZE, stdin);

    generateChecksum(data, strlen(data), checksum);

    printf("Checksum: %s\n", checksum);

    if (verifyChecksum(data, strlen(data), checksum)) {
        printf("Checksum is valid.\n");
    } else {
        printf("Checksum is invalid.\n");
    }

    return 0;
}