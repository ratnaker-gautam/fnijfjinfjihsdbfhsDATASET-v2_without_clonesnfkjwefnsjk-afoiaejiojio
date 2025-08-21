//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 50
#define FILE_NAME "data.csv"

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    int score;
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
} DataSet;

void loadData(DataSet* dataset) {
    FILE* file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    while (dataset->count < MAX_RECORDS && !feof(file)) {
        fscanf(file, "%49[^,],%49[^,],%d\n", 
                dataset->records[dataset->count].name, 
                dataset->records[dataset->count].email, 
                &dataset->records[dataset->count].score);
        dataset->count++;
    }

    fclose(file);
}

void displayRecords(const DataSet* dataset) {
    printf("Name                                   Email                           Score\n");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < dataset->count; i++) {
        printf("%-38s %-30s %d\n", dataset->records[i].name, dataset->records[i].email, dataset->records[i].score);
    }
}

void findTopScorers(const DataSet* dataset) {
    int maxScore = 0;

    // Find the maximum score
    for (int i = 0; i < dataset->count; i++) {
        if (dataset->records[i].score > maxScore) {
            maxScore = dataset->records[i].score;
        }
    }

    printf("\nTop Scorers (Score: %d):\n", maxScore);
    printf("Name                                   Email\n");
    printf("----------------------------------------------------------\n");

    for (int i = 0; i < dataset->count; i++) {
        if (dataset->records[i].score == maxScore) {
            printf("%-38s %-30s\n", dataset->records[i].name, dataset->records[i].email);
        }
    }
}

void calculateAverageScore(const DataSet* dataset) {
    int totalScore = 0;

    for (int i = 0; i < dataset->count; i++) {
        totalScore += dataset->records[i].score;
    }

    float averageScore = (float) totalScore / dataset->count;
    printf("\nAverage Score: %.2f\n", averageScore);
}

void filterRecordsByScore(const DataSet* dataset, int threshold) {
    printf("\nRecords with score greater than %d:\n", threshold);
    printf("Name                                   Email                           Score\n");
    printf("--------------------------------------------------------------------------------\n");

    for (int i = 0; i < dataset->count; i++) {
        if (dataset->records[i].score > threshold) {
            printf("%-38s %-30s %d\n", dataset->records[i].name, dataset->records[i].email, dataset->records[i].score);
        }
    }
}

int main() {
    DataSet dataset = { .count = 0 };
    
    loadData(&dataset);
    displayRecords(&dataset);
    findTopScorers(&dataset);
    calculateAverageScore(&dataset);

    int threshold;
    printf("\nEnter a score threshold to filter records: ");
    scanf("%d", &threshold);
    filterRecordsByScore(&dataset, threshold);

    return 0;
}