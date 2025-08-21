//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_TIME 60

struct fitness_data {
    char name[20];
    int age;
    int steps;
    int calories;
    time_t start_time;
    time_t end_time;
    int duration;
};

void add_data(struct fitness_data *data, int index) {
    printf("Enter name: ");
    scanf("%s", data[index].name);
    printf("Enter age: ");
    scanf("%d", &data[index].age);
    printf("Enter steps: ");
    scanf("%d", &data[index].steps);
    printf("Enter calories: ");
    scanf("%d", &data[index].calories);
    data[index].start_time = time(NULL);
}

void display_data(struct fitness_data data[], int size) {
    printf("\nFitness Data:\n");
    printf("Name\tAge\tSteps\tCalories\tStart Time\tEnd Time\tDuration\n");
    for (int i = 0; i < size; i++) {
        printf("%s\t%d\t%d\t%d\t%s\t%s\t%d\n", data[i].name, data[i].age, data[i].steps, data[i].calories, ctime(&data[i].start_time), ctime(&data[i].end_time), data[i].duration);
    }
}

void calculate_duration(struct fitness_data *data, int index) {
    data[index].end_time = time(NULL);
    data[index].duration = difftime(data[index].end_time, data[index].start_time);
}

int main() {
    struct fitness_data data[MAX_SIZE];
    int size = 0;

    printf("Welcome to the Fitness Tracker!\n");
    while (size < MAX_SIZE) {
        printf("Enter 1 to add data or 0 to exit: ");
        int choice;
        scanf("%d", &choice);
        if (choice == 1) {
            if (size == MAX_SIZE) {
                printf("Maximum size reached. Please delete some data to add more.\n");
            } else {
                add_data(data, size);
                size++;
            }
        } else if (choice == 0) {
            break;
        } else {
            printf("Invalid choice. Please enter 1 or 0.\n");
        }
    }

    while (1) {
        printf("\n1. Display Data\n2. Calculate Duration\n3. Exit\n");
        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                display_data(data, size);
                break;
            case 2:
                int index;
                printf("Enter index of data to calculate duration: ");
                scanf("%d", &index);
                if (index >= 0 && index < size) {
                    calculate_duration(data, index);
                    printf("Duration calculated for data at index %d.\n", index);
                } else {
                    printf("Invalid index.\n");
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice. Please enter 1, 2 or 3.\n");
        }
    }

    return 0;
}