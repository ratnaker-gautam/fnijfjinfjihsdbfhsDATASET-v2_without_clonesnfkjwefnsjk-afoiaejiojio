//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FITNESS_DATA 100

typedef struct {
    char name[50];
    int age;
    float weight;
    float height;
    float bmi;
} fitness_data;

fitness_data fitness_data_list[MAX_FITNESS_DATA];
int fitness_data_count = 0;

void add_fitness_data(char* name, int age, float weight, float height) {
    if (fitness_data_count >= MAX_FITNESS_DATA) {
        printf("Error: Maximum fitness data count reached.\n");
        return;
    }

    fitness_data_list[fitness_data_count].name[0] = '\0';
    strcat(fitness_data_list[fitness_data_count].name, name);
    fitness_data_list[fitness_data_count].age = age;
    fitness_data_list[fitness_data_count].weight = weight;
    fitness_data_list[fitness_data_count].height = height;
    fitness_data_list[fitness_data_count].bmi = (weight / (height * height)) * 703;

    fitness_data_count++;
}

void display_fitness_data() {
    printf("Name\tAge\tWeight\tHeight\tBMI\n");

    for (int i = 0; i < fitness_data_count; i++) {
        printf("%s\t%d\t%.2f\t%.2f\t%.2f\n", fitness_data_list[i].name, fitness_data_list[i].age, fitness_data_list[i].weight, fitness_data_list[i].height, fitness_data_list[i].bmi);
    }
}

int main() {
    fitness_data_count = 0;

    add_fitness_data("John Doe", 25, 75, 1.8);
    add_fitness_data("Jane Smith", 30, 60, 1.7);

    display_fitness_data();

    return 0;
}