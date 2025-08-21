//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LEN 50
#define DATA_LEN 100

// Structure to hold the user data
typedef struct {
    char name[NAME_LEN];
    int age;
    char occupation[DATA_LEN];
} UserData;

// Function to dynamically allocate memory for records
UserData *initDataArray(int size) {
    return (UserData *)malloc(size * sizeof(UserData));
}

// Function to read user data from a file
int readDataFromFile(const char *filename, UserData *dataArray) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return -1;
    }

    int count = 0;
    while (fscanf(file, "%49s %d %99[^\n]", dataArray[count].name, &dataArray[count].age, dataArray[count].occupation) == 3) {
        count++;
        if (count >= MAX_RECORDS) break; // Avoid overflow
    }

    fclose(file);
    return count; // Return the number of records read
}

// Function to analyze user data
void analyzeData(UserData *dataArray, int count) {
    int totalAge = 0;
    int occupationCount[MAX_RECORDS] = {0}; // To hold the count of each occupation
    char occupations[MAX_RECORDS][DATA_LEN];
    int uniqueOccupations = 0;

    for (int i = 0; i < count; i++) {
        totalAge += dataArray[i].age;

        // Check for unique occupations
        int found = 0;
        for (int j = 0; j < uniqueOccupations; j++) {
            if (strcmp(dataArray[i].occupation, occupations[j]) == 0) {
                occupationCount[j]++;
                found = 1;
                break;
            }
        }

        if (!found) {
            // New unique occupation
            strcpy(occupations[uniqueOccupations], dataArray[i].occupation);
            occupationCount[uniqueOccupations] = 1;
            uniqueOccupations++;
        }
    }

    // Displaying the analysis
    printf("Total records: %d\n", count);
    printf("Average age: %.2f\n", (float)totalAge / count);
    printf("Occupational distribution:\n");
    for (int i = 0; i < uniqueOccupations; i++) {
        printf("  %s: %d\n", occupations[i], occupationCount[i]);
    }
}

// Function to free allocated memory
void freeDataArray(UserData *dataArray) {
    free(dataArray);
}

int main() {
    UserData *dataArray = initDataArray(MAX_RECORDS);
    int recordCount;

    // Read data from a file called "userdata.txt"
    if ((recordCount = readDataFromFile("userdata.txt", dataArray)) < 0) {
        freeDataArray(dataArray);
        return EXIT_FAILURE;
    }

    // Analyze the data
    analyzeData(dataArray, recordCount);

    // Free allocated memory
    freeDataArray(dataArray);
    return EXIT_SUCCESS;
}