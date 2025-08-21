//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024

// Function to split a string by delimiter
char** split(char* str, char delimiter) {
    int count = 0;
    char* token;
    char** tokens = malloc(sizeof(char*));
    tokens[0] = strdup(str);
    for (token = strtok(tokens[0], delimiter); token!= NULL; token = strtok(NULL, delimiter)) {
        count++;
        tokens = realloc(tokens, sizeof(char*) * count);
        tokens[count-1] = strdup(token);
    }
    return tokens;
}

// Function to read a CSV file
void* read_csv_file(void* arg) {
    FILE* file = (FILE*) arg;
    char line[MAX_LINE_LENGTH];
    char delimiter = ',';
    char* row;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        row = split(line, delimiter);
        printf("Row: ");
        for (int i = 0; row[i]!= NULL; i++) {
            printf("%s ", row[i]);
        }
        printf("\n");
        for (int i = 0; row[i]!= NULL; i++) {
            free(row[i]);
        }
        free(row);
    }
    return NULL;
}

// Main function
int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, read_csv_file, (void*) file);
    pthread_join(thread_id, NULL);
    fclose(file);
    return 0;
}