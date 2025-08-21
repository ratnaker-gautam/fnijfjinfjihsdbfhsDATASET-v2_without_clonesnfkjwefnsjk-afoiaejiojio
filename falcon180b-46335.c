//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0

typedef struct {
    char name[20];
    int age;
    int weight;
    int height;
} person;

person create_person(char* name, int age, int weight, int height) {
    person p = {
       .name = name,
       .age = age,
       .weight = weight,
       .height = height
    };
    return p;
}

int main() {
    person user = create_person("John Doe", 30, 80, 180);
    printf("Welcome, %s!\n", user.name);

    int choice;
    do {
        printf("\nFitness Tracker Menu:\n");
        printf("1. Record Exercise\n");
        printf("2. View Exercise Log\n");
        printf("3. Calculate BMI\n");
        printf("4. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the type of exercise (e.g. running, cycling): ");
                char exercise_type[20];
                scanf("%s", exercise_type);
                printf("Enter the duration (in minutes): ");
                int duration;
                scanf("%d", &duration);
                printf("Exercise recorded.\n");
                break;
            case 2:
                printf("Exercise Log:\n");
                break;
            case 3:
                double bmi = (user.weight / (user.height * user.height)) * 703;
                printf("Your BMI is %.2f.\n", bmi);
                break;
            case 4:
                printf("Goodbye, %s!\n", user.name);
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}