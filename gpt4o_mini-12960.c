//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float height; // in centimeters
    float weight; // in kilograms
} Person;

typedef struct {
    Person persons[MAX_ENTRIES];
    int count;
} Database;

// Function to calculate the BMI (Body Mass Index)
float calculate_bmi(float weight, float height) {
    return weight / ((height / 100) * (height / 100));
}

// Function to read the data from the file
void read_data(Database *db, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    db->count = 0;
    while (fscanf(file, "%49s %d %f %f", 
                  db->persons[db->count].name, 
                  &db->persons[db->count].age, 
                  &db->persons[db->count].height, 
                  &db->persons[db->count].weight) == 4) {
        db->count++;
        if (db->count >= MAX_ENTRIES) {
            fprintf(stderr, "Maximum entries reached. Stopping reading data.\n");
            break;
        }
    }

    fclose(file);
}

// Function to perform data mining: Calculate average BMI
void average_bmi(Database *db) {
    float total_bmi = 0;
    for (int i = 0; i < db->count; i++) {
        float bmi = calculate_bmi(db->persons[i].weight, db->persons[i].height);
        total_bmi += bmi;
    }
    printf("Average BMI: %.2f\n", total_bmi / db->count);
}

// Function to get maximum and minimum age
void age_statistics(Database *db) {
    int min_age = db->persons[0].age;
    int max_age = db->persons[0].age;

    for (int i = 1; i < db->count; i++) {
        if (db->persons[i].age < min_age) {
            min_age = db->persons[i].age;
        }
        if (db->persons[i].age > max_age) {
            max_age = db->persons[i].age;
        }
    }

    printf("Minimum Age: %d\n", min_age);
    printf("Maximum Age: %d\n", max_age);
}

// Function to display entries of people with above-average BMI
void above_average_bmi(Database *db) {
    float total_bmi = 0;
    for (int i = 0; i < db->count; i++) {
        total_bmi += calculate_bmi(db->persons[i].weight, db->persons[i].height);
    }
    float avg_bmi = total_bmi / db->count;

    printf("Persons with above-average BMI (%.2f):\n", avg_bmi);
    for (int i = 0; i < db->count; i++) {
        float bmi = calculate_bmi(db->persons[i].weight, db->persons[i].height);
        if (bmi > avg_bmi) {
            printf("Name: %s, Age: %d, Height: %.2f cm, Weight: %.2f kg, BMI: %.2f\n",
                   db->persons[i].name, 
                   db->persons[i].age, 
                   db->persons[i].height, 
                   db->persons[i].weight, 
                   bmi);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <data_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Database db;
    read_data(&db, argv[1]);
    
    average_bmi(&db);
    age_statistics(&db);
    above_average_bmi(&db);

    return EXIT_SUCCESS;
}