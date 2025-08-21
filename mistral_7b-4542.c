//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LEN 100

typedef struct {
    char name[MAX_LEN];
    int age;
    double height;
} Person;

typedef struct {
    char artifact[MAX_LEN];
    int weight;
    Person owner;
} Artifact;

void print_person(Person p) {
    printf("Name: %s, Age: %d, Height: %.2f\n", p.name, p.age, p.height);
}

void print_artifact(Artifact a) {
    printf("Artifact: %s, Weight: %d g, Owner: ", a.artifact, a.weight);
    print_person(a.owner);
}

Artifact find_missing_artifact(Artifact* list, int n) {
    Artifact missing_artifact = {0};
    int i;

    for (i = 0; i < n; i++) {
        if (list[i].weight <= 0) {
            missing_artifact = list[i];
            break;
        }

        list[i].weight--; // simulate weight reduction due to investigation
    }

    return missing_artifact;
}

int main(void) {
    Artifact artifacts[3] = {
        {"The Eye of Horus", 150, {.age = 45, .height = 1.82}},
        {"The Spear of Destiny", 200, {.age = 35, .height = 1.75}},
        {"The Philosopher's Stone", 50, {.age = 55, .height = 1.91}}
    };

    Artifact missing_artifact = find_missing_artifact(artifacts, 3);

    if (missing_artifact.weight <= 0) {
        printf("The missing artifact was found:\n");
        print_artifact(missing_artifact);
    } else {
        printf("Artifact not found.\n");
    }

    return 0;
}