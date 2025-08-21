//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_FIELDS 100

// Function to create an exciting and thrilling CSV reader that reads like a soap opera!
void processCSV(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Oh no! I couldn't open the dramatic CSV file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    printf("🎭 Welcome to the 'CSV Soap Opera' - where every cell counts!\n");

    int line_number = 0;
    while (fgets(buffer, BUFFER_SIZE, file)) {
        line_number++;
        printf("📜 Processing line %d: ", line_number);

        char *fields[MAX_FIELDS];
        int field_count = 0;

        char *token = strtok(buffer, ",");
        while (token != NULL && field_count < MAX_FIELDS) {
            fields[field_count++] = token;
            token = strtok(NULL, ",");
        }

        // Adds some drama for each field
        for (int i = 0; i < field_count; i++) {
            if (i % 2 == 0) {
                printf("Oh my! Field %d: '%s' - What a twist!\n", i + 1, fields[i]);
            } else {
                printf("Field %d: '%s' - That's unexpected!\n", i + 1, fields[i]);
            }
        }

        printf("🎉 Drama of line %d completed! Let's await the next episode...\n", line_number);
    }

    fclose(file);
    printf("📅 The CSV reading saga has ended. Tune in next time!\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "📢 Hey! You must provide a CSV file name as: %s <filename>.csv\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *filename = argv[1];
    printf("🚀 Starting the CSV viewer: %s\n", filename);
    
    processCSV(filename);

    return 0;
}