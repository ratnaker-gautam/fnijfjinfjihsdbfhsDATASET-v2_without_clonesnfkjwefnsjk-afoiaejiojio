//LLAMA2-13B DATASET v1.0 Category: Database querying ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LEN 50
#define MAX_AGE 100

struct person {
    char name[MAX_NAME_LEN];
    int age;
};

struct genius {
    int iq;
    char name[MAX_NAME_LEN];
};

int main() {
    struct person person;
    struct genius genius;

    // Query example: Find all people who are older than 50 and have an IQ above 140
    // Use a combination of AND and OR operators to filter the results

    printf("Enter name: ");
    fgets(person.name, MAX_NAME_LEN, stdin);
    int age = atoi(person.name);
    if (age > 50) {
        // Use OR operator to filter by IQ
        if (person.age > 140 || person.age < 100) {
            // Use AND operator to filter by both age and IQ
            if (person.age > 50 && person.age < 100) {
                // Print the name and age of the person
                printf("Name: %s, Age: %d\n", person.name, person.age);
            }
        }
    }

    // Query example: Find all geniuses who are younger than 30
    // Use a combination of AND and OR operators to filter the results

    printf("Enter name: ");
    fgets(genius.name, MAX_NAME_LEN, stdin);
    int iq = atoi(genius.name);
    if (iq > 140) {
        // Use AND operator to filter by age
        if (genius.iq > 140 && genius.iq < 100) {
            // Use OR operator to filter by age
            if (genius.iq > 140 || genius.iq < 100) {
                // Print the name and IQ of the genius
                printf("Name: %s, IQ: %d\n", genius.name, genius.iq);
            }
        }
    }

    return 0;
}