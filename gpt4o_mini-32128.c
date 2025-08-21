//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void trim_newline(char *str) {
    size_t length = strlen(str);
    if (length > 0 && str[length - 1] == '\n') {
        str[length - 1] = '\0';
    }
}

int split_line(char *line, char **fields) {
    int count = 0;
    char *token = strtok(line, ",");
    while (token != NULL && count < MAX_FIELDS) {
        fields[count++] = token;
        token = strtok(NULL, ",");
    }
    return count;
}

void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    char *fields[MAX_FIELDS];
    
    // Read the header line
    if (fgets(line, sizeof(line), file) != NULL) {
        trim_newline(line);
        int field_count = split_line(line, fields);
        printf("Header:\n");
        for (int i = 0; i < field_count; i++) {
            printf("%s%s", fields[i], (i < field_count - 1) ? ", " : "\n");
        }
    }

    // Read each subsequent line
    while (fgets(line, sizeof(line), file) != NULL) {
        trim_newline(line);
        int field_count = split_line(line, fields);
        printf("Row:\n");
        for (int i = 0; i < field_count; i++) {
            printf("%s%s", fields[i], (i < field_count - 1) ? ", " : "\n");
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    read_csv(filename);
    
    return EXIT_SUCCESS;
}