//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// The seven suspects
typedef struct {
    char *name;
    int age;
    char *occupation;
} suspect;

// An array of the suspects
suspect suspects[] = {
    {"Charles Cavendish", 22, "Duke"},
    {"Irene Adler", 29, "Adventuress"},
    {"Ethelinda Crocker", 31, "Governess"},
    {"Henry Baskerville", 36, "Baronet"},
    {"Jack Stapleton", 38, "Naturalist"},
    {"James Moriarty", 42, "Criminal mastermind"},
    {"Mycroft Holmes", 45, "Government official"}
};

// The number of suspects
#define NUM_SUSPECTS 7

// Compare two suspects by age
int compare_age(const void *a, const void *b) {
    const suspect *suspect1 = (const suspect *)a;
    const suspect *suspect2 = (const suspect *)b;

    return suspect1->age - suspect2->age;
}

// Compare two suspects by name
int compare_name(const void *a, const void *b) {
    const suspect *suspect1 = (const suspect *)a;
    const suspect *suspect2 = (const suspect *)b;

    return strcmp(suspect1->name, suspect2->name);
}

// Compare two suspects by occupation
int compare_occupation(const void *a, const void *b) {
    const suspect *suspect1 = (const suspect *)a;
    const suspect *suspect2 = (const suspect *)b;

    return strcmp(suspect1->occupation, suspect2->occupation);
}

// Print the suspects
void print_suspects(suspect *suspects, int num_suspects) {
    for (int i = 0; i < num_suspects; i++) {
        printf("%s, %d, %s\n", suspects[i].name, suspects[i].age, suspects[i].occupation);
    }
}

int main() {
    // Sort the suspects by age
    qsort(suspects, NUM_SUSPECTS, sizeof(suspect), compare_age);

    printf("Suspects sorted by age:\n");
    print_suspects(suspects, NUM_SUSPECTS);

    // Sort the suspects by name
    qsort(suspects, NUM_SUSPECTS, sizeof(suspect), compare_name);

    printf("\nSuspects sorted by name:\n");
    print_suspects(suspects, NUM_SUSPECTS);

    // Sort the suspects by occupation
    qsort(suspects, NUM_SUSPECTS, sizeof(suspect), compare_occupation);

    printf("\nSuspects sorted by occupation:\n");
    print_suspects(suspects, NUM_SUSPECTS);

    return 0;
}