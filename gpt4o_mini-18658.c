//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STARSHIP_NAME_SIZE 100
#define MAX_ROWS 100
#define MAX_COLUMNS 10

typedef struct {
    char name[STARSHIP_NAME_SIZE];
    char data[MAX_ROWS][MAX_COLUMNS][STARSHIP_NAME_SIZE];
    int rowCount;
    int columnCount;
} StarfleetCSV;

void initializeStarshipCSV(StarfleetCSV* starship) {
    strcpy(starship->name, "Starship CSV Reader");
    starship->rowCount = 0;
    starship->columnCount = 0;
}

int countColumns(char* line) {
    int count = 0;
    char* token = strtok(line, ",");
    while (token != NULL) {
        count++;
        token = strtok(NULL, ",");
    }
    return count;
}

void parseCSVFile(StarfleetCSV* starship, const char* fileName) {
    FILE* file = fopen(fileName, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s!\n", fileName);
        exit(EXIT_FAILURE);
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        if (starship->rowCount >= MAX_ROWS) {
            fprintf(stderr, "Error: Maximum row limit reached!\n");
            break;
        }
        // Replace newline character with a null terminator
        line[strcspn(line, "\n")] = 0;

        starship->columnCount = countColumns(line);
        char* token = strtok(line, ",");
        int columnIndex = 0;
        
        while (token != NULL && columnIndex < MAX_COLUMNS) {
            strcpy(starship->data[starship->rowCount][columnIndex++], token);
            token = strtok(NULL, ",");
        }

        starship->rowCount++;
    }

    fclose(file);
}

void displayStarshipData(StarfleetCSV* starship) {
    printf("==== %s ====\n", starship->name);
    for (int i = 0; i < starship->rowCount; i++) {
        for (int j = 0; j < starship->columnCount; j++) {
            printf("%s ", starship->data[i][j]);
        }
        printf("\n");
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    StarfleetCSV starship;
    initializeStarshipCSV(&starship);
    parseCSVFile(&starship, argv[1]);
    displayStarshipData(&starship);

    return EXIT_SUCCESS;
}