//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NAME_LENGTH 100
#define MAX_RECORDS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Record;

void trim_newline(char *str) {
    char *newline = strchr(str, '\n');
    if (newline) {
        *newline = '\0';
    }
}

void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    Record records[MAX_RECORDS];
    int record_count = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        if (record_count >= MAX_RECORDS) {
            printf("Reached max record limit of %d\n", MAX_RECORDS);
            break;
        }

        trim_newline(line);
        
        char *token = strtok(line, ",");
        if (token != NULL) {
            strncpy(records[record_count].name, token, MAX_NAME_LENGTH);
        }

        token = strtok(NULL, ",");
        if (token != NULL) {
            records[record_count].age = atoi(token);
        }

        record_count++;
    }

    fclose(file);

    printf("\n--- CSV Records ---\n");
    for (int i = 0; i < record_count; i++) {
        printf("Name: %s, Age: %d\n", records[i].name, records[i].age);
    }
}

int main() {
    const char *filename = "data.csv"; // Change this to your CSV file name
    printf("Reading CSV file: %s\n", filename);
    read_csv(filename);
    
    return 0;
}