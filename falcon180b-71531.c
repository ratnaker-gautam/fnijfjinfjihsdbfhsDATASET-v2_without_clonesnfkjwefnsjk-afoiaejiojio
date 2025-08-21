//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int calculate_checksum(char* data, int length) {
    int checksum = 0;
    for (int i = 0; i < length; i++) {
        checksum += data[i];
    }
    return checksum % 256;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE* file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(1);
    }

    char buffer[MAX_LINE_LENGTH];
    int length = 0;

    while (fgets(buffer, MAX_LINE_LENGTH, file)!= NULL) {
        length += strlen(buffer);
    }

    char* data = malloc(length + 1);
    if (data == NULL) {
        printf("Error allocating memory\n");
        exit(1);
    }

    memset(data, 0, length + 1);

    rewind(file);

    while (fgets(buffer, MAX_LINE_LENGTH, file)!= NULL) {
        strcat(data, buffer);
    }

    int checksum = calculate_checksum(data, length);

    printf("Checksum: %d\n", checksum);

    free(data);
    fclose(file);

    return 0;
}