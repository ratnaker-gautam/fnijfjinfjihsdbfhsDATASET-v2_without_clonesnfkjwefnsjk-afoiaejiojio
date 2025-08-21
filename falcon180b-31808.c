//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 1000

void generateChecksum(char* data, int size, char* checksum);
bool validateChecksum(char* data, int size, char* checksum);

int main() {
    char data[MAX_SIZE];
    char checksum[MAX_SIZE];
    int size;

    printf("Enter the data to be checksummed: ");
    fgets(data, MAX_SIZE, stdin);
    size = strlen(data);

    generateChecksum(data, size, checksum);

    printf("Checksum: %s\n", checksum);

    if(validateChecksum(data, size, checksum)) {
        printf("Checksum validation successful!\n");
    } else {
        printf("Checksum validation failed.\n");
    }

    return 0;
}

void generateChecksum(char* data, int size, char* checksum) {
    int i;
    int sum = 0;

    for(i=0; i<size; i++) {
        sum += (int)data[i];
    }

    sprintf(checksum, "%d", sum);
}

bool validateChecksum(char* data, int size, char* checksum) {
    int i;
    int sum = 0;

    for(i=0; i<size; i++) {
        sum += (int)data[i];
    }

    if(sum == atoi(checksum)) {
        return true;
    } else {
        return false;
    }
}