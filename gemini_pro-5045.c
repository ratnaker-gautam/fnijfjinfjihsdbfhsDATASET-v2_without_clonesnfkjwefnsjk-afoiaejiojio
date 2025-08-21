//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A very weird data structure that will hold our data
typedef struct {
    char *name;
    int age;
    double weight;
    char favorite_food[32];
} funny_data;

// Let's create an array of our weird data structure
funny_data funny_array[] = {
    {"Bob", 25, 80.5, "Pizza"},
    {"Alice", 30, 65.3, "Pasta"},
    {"John", 35, 90.1, "Hamburger"},
    {"Mary", 40, 55.7, "Salad"},
    {"Tom", 45, 75.9, "Steak"}
};

// The main function where the data mining magic happens
int main() {
    // Let's find the heaviest person
    funny_data *heaviest = NULL;
    for (int i = 0; i < 5; i++) {
        if (!heaviest || funny_array[i].weight > heaviest->weight) {
            heaviest = &funny_array[i];
        }
    }

    // Now let's find the oldest person
    funny_data *oldest = NULL;
    for (int i = 0; i < 5; i++) {
        if (!oldest || funny_array[i].age > oldest->age) {
            oldest = &funny_array[i];
        }
    }

    // And finally, let's find the person who loves pasta the most
    funny_data *pasta_lover = NULL;
    for (int i = 0; i < 5; i++) {
        if (!pasta_lover || strcmp(funny_array[i].favorite_food, "Pasta") == 0) {
            pasta_lover = &funny_array[i];
        }
    }

    // Now let's print out our findings
    printf("The heaviest person is %s, who weighs %.1f kg.\n", heaviest->name, heaviest->weight);
    printf("The oldest person is %s, who is %d years old.\n", oldest->name, oldest->age);
    printf("The person who loves pasta the most is %s.\n", pasta_lover->name);

    return 0;
}