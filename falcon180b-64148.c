//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE 1000000
#define VIRUS_SIGNATURE "VIRUS"
#define VIRUS_LENGTH 5
#define MAX_LINE_LENGTH 1024

int is_virus(char *line);
void scan_file(FILE *file);

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        exit(1);
    }

    scan_file(file);

    fclose(file);
    return 0;
}

int is_virus(char *line) {
    int i;
    for (i = 0; i < strlen(line) - VIRUS_LENGTH + 1; i++) {
        if (strncasecmp(line + i, VIRUS_SIGNATURE, VIRUS_LENGTH) == 0) {
            return 1;
        }
    }
    return 0;
}

void scan_file(FILE *file) {
    char line[MAX_LINE_LENGTH];
    int line_number = 1;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strlen(line) > MAX_LINE_LENGTH - 1) {
            printf("Warning: line %d is too long and was truncated\n", line_number);
        }
        if (is_virus(line)) {
            printf("Virus found in line %d: %s\n", line_number, line);
        }
        line_number++;
    }
}