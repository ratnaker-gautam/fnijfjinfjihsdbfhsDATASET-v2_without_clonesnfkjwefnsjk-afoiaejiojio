//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 20

typedef struct ShapeShiftingBeing {
    char name[MAX_NAME_LENGTH];
    int health;
    int strength;
    int intelligence;
    struct ShapeShiftingBeing* next;
} ShapeShiftingBeing;

ShapeShiftingBeing* head = NULL;

void addShapeShiftingBeing(char* name, int health, int strength, int intelligence) {
    ShapeShiftingBeing* newBeing = malloc(sizeof(ShapeShiftingBeing));
    strcpy(newBeing->name, name);
    newBeing->health = health;
    newBeing->strength = strength;
    newBeing->intelligence = intelligence;
    newBeing->next = NULL;

    if (head == NULL) {
        head = newBeing;
    } else {
        head->next = newBeing;
        head = newBeing;
    }
}

void interactWithBeing(ShapeShiftingBeing* being) {
    printf("You interact with %s.", being->name);
    printf("\nWhat do you want to do? (e.g. attack, defend, talk): ");
    char command[MAX_NAME_LENGTH];
    scanf("%s", command);

    switch (command[0]) {
        case 'a':
            printf("You attacked %s.\n", being->name);
            being->health--;
            break;
        case 'd':
            printf("You defended against %s.\n", being->name);
            break;
        case 't':
            printf("You talked to %s.\n", being->name);
            break;
        default:
            printf("Invalid command.\n");
    }

    if (being->health <= 0) {
        printf("%s has died.\n", being->name);
        removeShapeShiftingBeing(being->name);
    }
}

void removeShapeShiftingBeing(char* name) {
    ShapeShiftingBeing* previous = NULL;
    ShapeShiftingBeing* current = head;

    while (current) {
        if (strcmp(current->name, name) == 0) {
            if (previous) {
                previous->next = current->next;
            } else {
                head = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }

    printf("Error: %s not found.\n", name);
}

int main() {
    addShapeShiftingBeing("John", 100, 80, 60);
    addShapeShiftingBeing("Mary", 80, 70, 50);
    addShapeShiftingBeing("Bob", 60, 60, 40);

    interactWithBeing(head);

    return 0;
}