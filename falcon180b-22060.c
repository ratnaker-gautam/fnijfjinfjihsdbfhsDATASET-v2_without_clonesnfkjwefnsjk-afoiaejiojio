//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1000
#define MAX_FILE_SIZE 1000000
#define BUFFER_SIZE 4096

static char buffer[BUFFER_SIZE];
static char line[MAX_LINE_LENGTH];
static FILE *file;
static int line_count = 0;

static void read_file(void) {
    char *result = fgets(buffer, BUFFER_SIZE, file);
    if (result == NULL) {
        fprintf(stderr, "Error reading file.\n");
        exit(1);
    }
    line_count++;
    if (line_count % 2 == 1) {
        strcpy(line, buffer);
    } else {
        strcat(line, buffer);
    }
}

static void calculate_checksum(void) {
    int sum = 0;
    for (int i = 0; i < strlen(line); i++) {
        if (isdigit(line[i])) {
            sum += line[i] - '0';
        } else if (isupper(line[i])) {
            sum += line[i] - 'A' + 10;
        } else if (islower(line[i])) {
            sum += line[i] - 'a' + 10;
        } else {
            sum += line[i] - 'A';
        }
    }
    printf("Checksum: %d\n", sum % 256);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file.\n");
        exit(1);
    }
    while (fgets(buffer, BUFFER_SIZE, file)) {
        if (strlen(buffer) > MAX_LINE_LENGTH) {
            fprintf(stderr, "Line too long.\n");
            exit(1);
        }
        strcpy(line, buffer);
        calculate_checksum();
    }
    fclose(file);
    return 0;
}