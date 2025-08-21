//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Keeper of our precious data
typedef struct Data {
    int age;
    char *name;
    float happiness;
} Data;

// Helper function to print out our data samples
void print_data(Data *data, int size) {
    for (int i = 0; i < size; i++) {
        printf("Name: %s\n", data[i].name);
        printf("Age: %d\n", data[i].age);
        printf("Happiness: %.2f\n\n", data[i].happiness);
    }
}

// The main event: analyzing our data!
int main() {
    // Let's create some colorful characters!
    Data data[] = {
        {25, "Alice", 0.9},
        {30, "Bob", 0.7},
        {35, "Carol", 0.8},
        {40, "Dave", 0.6},
        {45, "Eve", 0.5}
    };

    // Let's take a closer look at these folks!
    printf("Meet our data friends:\n");
    print_data(data, 5);

    // Time for some data mining: let's find the happiest person!
    int max_happiness_index = 0;
    for (int i = 1; i < 5; i++) {
        if (data[i].happiness > data[max_happiness_index].happiness) {
            max_happiness_index = i;
        }
    }

    // And the winner is...
    printf("\nThe happiest person is: %s\n", data[max_happiness_index].name);
    printf("May their joy spread like wildfire!\n");

    // Just for fun, let's calculate the average age of our friends:
    float average_age = 0;
    for (int i = 0; i < 5; i++) {
        average_age += data[i].age;
    }
    average_age /= 5;

    // And the average age is...
    printf("\nThe average age of our friends is: %.2f\n", average_age);

    // And let's not forget about our youngest friend!
    int min_age_index = 0;
    for (int i = 1; i < 5; i++) {
        if (data[i].age < data[min_age_index].age) {
            min_age_index = i;
        }
    }

    // Introducing the baby of the group...
    printf("\nThe youngest person is: %s\n", data[min_age_index].name);
    printf("May they stay young at heart forever!\n");

    // That's all for our data mining adventure! Stay curious, dear friends!
    return 0;
}