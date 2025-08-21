//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000
#define TRUE 1
#define FALSE 0

typedef struct {
    char *name;
    int size;
    char checksum[20];
} FILE_INFO;

int get_checksum(char *filename) {
    FILE_INFO file_info;
    FILE *file;
    char buffer[MAX_SIZE];
    int i, j, sum = 0;
    file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        return -1;
    }
    fseek(file, 0, SEEK_END);
    file_info.size = ftell(file);
    rewind(file);
    file_info.name = filename;
    while (fgets(buffer, MAX_SIZE, file)!= NULL) {
        for (i = 0; i < strlen(buffer); i++) {
            if (isalpha(buffer[i])) {
                sum += tolower(buffer[i]);
            }
        }
    }
    fclose(file);
    sprintf(file_info.checksum, "%d", sum % 256);
    return sum % 256;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    int checksum = get_checksum(argv[1]);
    if (checksum == -1) {
        return 1;
    }
    printf("Checksum for file %s is %s\n", argv[1], argv[1] + strlen(argv[1]) - 9);
    return 0;
}