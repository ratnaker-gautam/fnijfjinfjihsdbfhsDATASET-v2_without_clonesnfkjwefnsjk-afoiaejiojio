//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACY_LENGTH 1000
#define MAX_ELEMENTS 100
#define ELEMENTS_PER_CONSPIRACY 3

typedef struct {
    char *name;
    char *description;
} Element;

Element elements[MAX_ELEMENTS];
int num_elements = 0;

void generate_random_conspiracy() {
    int num_conspiracies = rand() % (MAX_ELEMENTS - ELEMENTS_PER_CONSPIRACY) + ELEMENTS_PER_CONSPIRACY;
    char conspiracy[MAX_CONSPIRACY_LENGTH] = "";
    int i;

    for (i = 0; i < num_conspiracies; i++) {
        int index = rand() % num_elements;
        strcat(conspiracy, elements[index].name);
        strcat(conspiracy, " ");
    }

    printf("Random Conspiracy: %s\n", conspiracy);
}

void add_element(char *name, char *description) {
    if (num_elements >= MAX_ELEMENTS) {
        printf("Error: Too many elements.\n");
        return;
    }

    elements[num_elements].name = strdup(name);
    elements[num_elements].description = strdup(description);
    num_elements++;
}

int main() {
    srand(time(NULL));

    add_element("Illuminati", "A secret society that controls world events");
    add_element("Area 51", "A top-secret military base where extraterrestrial life is studied");
    add_element("Flat Earth", "The belief that the Earth is flat rather than spherical");
    add_element("Chemtrails", "The theory that the trails left by airplanes are actually chemicals being sprayed into the atmosphere");
    add_element("Moon Landing Hoax", "The belief that the Apollo moon landings were faked by NASA");

    int choice;
    char input[100];

    do {
        printf("Enter 1 to generate a random conspiracy theory or 2 to add an element:\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                generate_random_conspiracy();
                break;
            case 2:
                printf("Enter the name of the element:\n");
                scanf("%s", input);
                printf("Enter the description of the element:\n");
                scanf("%s", input);
                add_element(input, input);
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 0);

    return 0;
}