//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000

int is_valid_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return 0;
    }
    fclose(file);
    return 1;
}

int is_valid_line(const char *line) {
    int length = strlen(line);
    if (length < 4 || length > MAX_LINE_LENGTH) {
        printf("Error: Invalid line length in file\n");
        return 0;
    }
    return 1;
}

int is_virus(const char *line) {
    int length = strlen(line);
    if (length > MAX_LINE_LENGTH) {
        printf("Error: Line too long, may contain virus\n");
        return 1;
    }
    int count = 0;
    for (int i = 0; i < length; i++) {
        if (isalpha(line[i])) {
            count++;
        }
    }
    if (count > 10) {
        printf("Error: Line contains too many alphabetic characters, may contain virus\n");
        return 1;
    }
    return 0;
}

void scan_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }
    char line[MAX_LINE_LENGTH];
    int virus_count = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (is_valid_line(line)) {
            if (is_virus(line)) {
                virus_count++;
            }
        }
    }
    printf("Scan complete, %d potential viruses found\n", virus_count);
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    if (!is_valid_file(argv[1])) {
        return 1;
    }
    scan_file(argv[1]);
    return 0;
}