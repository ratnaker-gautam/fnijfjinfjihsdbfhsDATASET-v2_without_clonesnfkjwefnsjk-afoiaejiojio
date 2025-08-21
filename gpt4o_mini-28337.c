//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELD_LENGTH 50

typedef struct {
    char name[MAX_FIELD_LENGTH];
    int age;
    float height;
    char gender[MAX_FIELD_LENGTH];
} Person;

void load_data(const char *filename, Person people[], int *count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open the file");
        return;
    }
    
    while (fscanf(file, "%49s %d %f %49s", 
                  people[*count].name, 
                  &people[*count].age,
                  &people[*count].height,
                  people[*count].gender) == 4) {
        (*count)++;
        if (*count >= MAX_RECORDS) {
            break;
        }
    }
    fclose(file);
}

void display_data(const Person people[], int count) {
    printf("\n%-15s %-5s %-7s %-10s\n", "Name", "Age", "Height", "Gender");
    printf("---------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-15s %-5d %-7.2f %-10s\n", 
               people[i].name, 
               people[i].age, 
               people[i].height, 
               people[i].gender);
    }
}

void compute_statistics(const Person people[], int count) {
    if (count == 0) return;

    int total_age = 0;
    float total_height = 0;
    for (int i = 0; i < count; i++) {
        total_age += people[i].age;
        total_height += people[i].height;
    }
    
    float avg_age = (float) total_age / count;
    float avg_height = total_height / count;

    printf("\nStatistics:\n");
    printf("Average Age: %.2f\n", avg_age);
    printf("Average Height: %.2f\n", avg_height);
}

void filter_by_gender(const Person people[], int count, const char *gender) {
    printf("\nPeople with gender '%s':\n", gender);
    printf("%-15s %-5s %-7s\n", "Name", "Age", "Height");
    printf("-----------------------------\n");
    for (int i = 0; i < count; i++) {
        if (strcmp(people[i].gender, gender) == 0) {
            printf("%-15s %-5d %-7.2f\n", 
                   people[i].name, 
                   people[i].age, 
                   people[i].height);
        }
    }
}

int main() {
    Person people[MAX_RECORDS];
    int count = 0;

    const char *filename = "data.txt"; // Your input file should have the required format
    
    load_data(filename, people, &count);
    
    display_data(people, count);
    compute_statistics(people, count);
    
    char gender_filter[MAX_FIELD_LENGTH];
    printf("\nEnter gender to filter (e.g. Male or Female): ");
    scanf("%49s", gender_filter);
    filter_by_gender(people, count, gender_filter);
    
    return 0;
}