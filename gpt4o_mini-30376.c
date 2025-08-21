//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 5
#define MAX_STR_LENGTH 100

typedef struct {
    char name[MAX_STR_LENGTH];
    int age;
    char profession[MAX_STR_LENGTH];
} Person;

void initialize_database(Person *db) {
    const char *names[] = {"Alice", "Bob", "Charlie", "Diana", "Edward"};
    const char *professions[] = {"Artist", "Scientist", "Dreamer", "Philosopher", "Traveler"};

    for (int i = 0; i < MAX_ENTRIES; ++i) {
        strcpy(db[i].name, names[i]);
        db[i].age = rand() % 100;
        strcpy(db[i].profession, professions[i]);
    }
}

void print_database(const Person *db) {
    printf("Database of Surreal Entities:\n");
    for (int i = 0; i < MAX_ENTRIES; i++) {
        printf("Entry %d:\n", i + 1);
        printf("    Name: %s\n", db[i].name);
        printf("    Age: %d\n", db[i].age);
        printf("    Profession: %s\n", db[i].profession);
    }
}

void random_query(const Person *db) {
    int index = rand() % MAX_ENTRIES;
    printf("\nIn the kaleidoscope of queries, a light shines on:\n");
    printf("Name: %s, Age: %d, Profession: %s\n", db[index].name, db[index].age, db[index].profession);
}

void add_random_entry(Person *db) {
    Person new_entry;

    printf("\nA new entity emerges from the void:\n");
    printf("Enter name (less than %d characters): ", MAX_STR_LENGTH);
    fgets(new_entry.name, MAX_STR_LENGTH, stdin);
    strtok(new_entry.name, "\n"); // Remove newline

    new_entry.age = rand() % 100;
    printf("Age assigned by the cosmic randomness: %d\n", new_entry.age);

    printf("Enter profession (less than %d characters): ", MAX_STR_LENGTH);
    fgets(new_entry.profession, MAX_STR_LENGTH, stdin);
    strtok(new_entry.profession, "\n"); // Remove newline

    if (MAX_ENTRIES > 5) { // Randomly replace an entry if overflow occurs
        int replace_index = rand() % MAX_ENTRIES;
        db[replace_index] = new_entry;
        printf("Entity replaces entry %d in the database of dreams.\n", replace_index + 1);
    } else {
        db[MAX_ENTRIES - 1] = new_entry;
        printf("Entity added as the final whisper in this surreal database.\n");
    }
}

void surrealize_database(Person *db) {
    for (int i = 0; i < MAX_ENTRIES; ++i) {
        // Transform names
        char temp[MAX_STR_LENGTH];
        snprintf(temp, sizeof(temp), "The Eternal %s", db[i].name);
        strncpy(db[i].name, temp, MAX_STR_LENGTH);

        // Adjust age to cosmic proportions
        db[i].age += (rand() % 10) - 5; // Adjust around +5 or -5

        // Alter professions
        if (rand() % 2) {
            strncat(db[i].profession, " & Alchemist", MAX_STR_LENGTH - strlen(db[i].profession) - 1);
        }
    }
}

int main() {
    srand(time(NULL));

    Person database[MAX_ENTRIES];

    initialize_database(database);
    print_database(database);
    random_query(database);
    add_random_entry(database);
    surrealize_database(database);
    print_database(database);

    printf("\nAlas, the database reaches an eerie conclusion, slipping back into the void...\n");

    return 0;
}