//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int age;
    char *city;
} person;

int main() {
    // Create an array of 10 people
    person people[10];

    // Initialize the people array
    people[0].name = "John";
    people[0].age = 30;
    people[0].city = "New York";
    people[1].name = "Jane";
    people[1].age = 25;
    people[1].city = "Los Angeles";
    people[2].name = "Bob";
    people[2].age = 40;
    people[2].city = "Chicago";
    people[3].name = "Alice";
    people[3].age = 35;
    people[3].city = "Houston";
    people[4].name = "Tom";
    people[4].age = 20;
    people[4].city = "Phoenix";
    people[5].name = "Mary";
    people[5].age = 25;
    people[5].city = "San Antonio";
    people[6].name = "David";
    people[6].age = 40;
    people[6].city = "Dallas";
    people[7].name = "Susan";
    people[7].age = 30;
    people[7].city = "Fort Worth";
    people[8].name = "Mark";
    people[8].age = 25;
    people[8].city = "Austin";
    people[9].name = "Linda";
    people[9].age = 20;
    people[9].city = "El Paso";

    // Print the names of all the people in the database
    for (int i = 0; i < 10; i++) {
        printf("%s\n", people[i].name);
    }

    // Find the oldest person in the database
    int oldest_age = 0;
    int oldest_index = -1;
    for (int i = 0; i < 10; i++) {
        if (people[i].age > oldest_age) {
            oldest_age = people[i].age;
            oldest_index = i;
        }
    }

    // Print the name of the oldest person in the database
    printf("The oldest person in the database is %s\n", people[oldest_index].name);

    // Find the youngest person in the database
    int youngest_age = 100;
    int youngest_index = -1;
    for (int i = 0; i < 10; i++) {
        if (people[i].age < youngest_age) {
            youngest_age = people[i].age;
            youngest_index = i;
        }
    }

    // Print the name of the youngest person in the database
    printf("The youngest person in the database is %s\n", people[youngest_index].name);

    return 0;
}