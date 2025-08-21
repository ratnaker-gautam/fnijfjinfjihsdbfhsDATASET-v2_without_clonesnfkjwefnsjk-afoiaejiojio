//Falcon2-11B DATASET v1.0 Category: Greedy Algorithms ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

// Define a struct to represent a person
struct Person {
    int age;
    int height;
};

// Function to calculate the age-height ratio for a person
int calculateAgeHeightRatio(struct Person person) {
    int ageHeightRatio = person.age * person.height;
    return ageHeightRatio;
}

// Function to select the person with the highest age-height ratio
struct Person selectHighestAgeHeightRatioPerson(struct Person* people, int numPeople) {
    struct Person highestRatioPerson = people[0];
    int highestRatio = calculateAgeHeightRatio(highestRatioPerson);

    for (int i = 1; i < numPeople; i++) {
        int ratio = calculateAgeHeightRatio(people[i]);
        if (ratio > highestRatio) {
            highestRatio = ratio;
            highestRatioPerson = people[i];
        }
    }

    return highestRatioPerson;
}

int main() {
    // Define an array of people
    struct Person people[] = {
        {20, 170},
        {25, 175},
        {22, 180},
        {19, 160},
        {24, 185},
    };

    // Define the number of people
    int numPeople = sizeof(people) / sizeof(people[0]);

    // Select the person with the highest age-height ratio
    struct Person highestAgeHeightRatioPerson = selectHighestAgeHeightRatioPerson(people, numPeople);

    // Print the selected person
    printf("Selected Person: Age = %d, Height = %d\n", highestAgeHeightRatioPerson.age, highestAgeHeightRatioPerson.height);

    return 0;
}