//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: shocked
#include <stdio.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    double height;
    double weight;
} Person;

Person people[MAX_ENTRIES];
int num_people = 0;

void add_person() {
    if (num_people >= MAX_ENTRIES) {
        printf("Sorry, the maximum number of people has been reached.\n");
        return;
    }
    Person *person = &people[num_people];
    printf("Enter the name of the person: ");
    scanf("%s", person->name);
    printf("Enter the age of the person: ");
    scanf("%d", &person->age);
    printf("Enter the height of the person in centimeters: ");
    scanf("%lf", &person->height);
    printf("Enter the weight of the person in kilograms: ");
    scanf("%lf", &person->weight);
    num_people++;
}

void display_all_people() {
    printf("Name\tAge\tHeight\tWeight\n");
    for (int i = 0; i < num_people; i++) {
        printf("%s\t%d\t%.2lf\t%.2lf\n", people[i].name, people[i].age, people[i].height, people[i].weight);
    }
}

void main() {
    printf("Welcome to the Fitness Tracker!\n");
    while (1) {
        printf("What would you like to do?\n");
        printf("1. Add a person\n");
        printf("2. Display all people\n");
        printf("3. Exit\n");
        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                add_person();
                break;
            case 2:
                display_all_people();
                break;
            case 3:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
}