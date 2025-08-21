//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void process_csv_line(char *line) {
    char *fields[MAX_FIELDS];
    int i = 0;
    char *token = strtok(line, ",");
    
    while (token != NULL && i < MAX_FIELDS) {
        fields[i++] = token;
        token = strtok(NULL, ",");
    }
    
    // Display each field
    for (int j = 0; j < i; j++) {
        printf("Field %d: %s\n", j + 1, fields[j]);
    }
}

void read_csv(const char *filename) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];

    fp = fopen(filename, "r");
    if (!fp) {
        perror("File opening failed");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = 0;
        process_csv_line(line);
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <csv_file_name>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    read_csv(argv[1]);

    return EXIT_SUCCESS;
}