//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_TYPES 10
#define LOG_FILE "sample.log"

// Structure to hold log type information
typedef struct {
    char type[20];
    int count;
} LogType;

// Function prototypes
void analyzeLogs(LogType types[], int *type_count);
void displayResults(LogType types[], int type_count);
void queryLogCounts(LogType types[], int type_count);

// Main function
int main() {
    LogType logTypes[MAX_LOG_TYPES];
    int logTypeCount = 0;

    // Analyzing the logs
    analyzeLogs(logTypes, &logTypeCount);

    // Display the results of analysis
    displayResults(logTypes, logTypeCount);

    // User querying
    queryLogCounts(logTypes, logTypeCount);

    return 0;
}

// Function to analyze logs
void analyzeLogs(LogType types[], int *type_count) {
    FILE *file = fopen(LOG_FILE, "r");
    char line[MAX_LINE_LENGTH];

    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", LOG_FILE);
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " ");
        if (token) {
            int found = 0;
            for (int i = 0; i < *type_count; i++) {
                if (strcmp(types[i].type, token) == 0) {
                    types[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found && *type_count < MAX_LOG_TYPES) {
                strcpy(types[*type_count].type, token);
                types[*type_count].count = 1;
                (*type_count)++;
            }
        }
    }

    fclose(file);
}

// Function to display results
void displayResults(LogType types[], int type_count) {
    printf("Log Analysis Results:\n");
    printf("---------------------\n");
    for (int i = 0; i < type_count; i++) {
        printf("%s: %d occurrences\n", types[i].type, types[i].count);
    }
    printf("---------------------\n");
}

// Function for user querying
void queryLogCounts(LogType types[], int type_count) {
    char query[20];
    printf("Enter a log type to query its count (or type 'exit' to quit): ");
    
    while (1) {
        scanf("%s", query);
        
        if (strcmp(query, "exit") == 0) {
            break;
        }

        int found = 0;
        for (int i = 0; i < type_count; i++) {
            if (strcmp(types[i].type, query) == 0) {
                printf("Count of %s: %d\n", query, types[i].count);
                found = 1;
                break;
            }
        }
        
        if (!found) {
            printf("Log type '%s' not found. Please try again.\n", query);
        }
        
        printf("Enter another log type to query (or type 'exit' to quit): ");
    }
}