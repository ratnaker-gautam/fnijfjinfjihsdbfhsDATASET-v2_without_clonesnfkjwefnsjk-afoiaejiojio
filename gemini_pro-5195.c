//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: post-apocalyptic
// Amidst the desolate wasteland of the apocalypse, a flicker of ingenuity emerges.

#include <stdio.h>
#include <stdlib.h>

// Our ravaged database, remnants of a lost civilization.
typedef struct {
    char *name;
    char *address;
    int age;
} Survivor;

// A rusty old index, connecting the fragments of information.
typedef struct {
    int index;
    Survivor *survivor;
} IndexEntry;

// A shattered and scattered index system, a lifeline in the ruins.
IndexEntry *index;

// An archive of survivors, a testament to the indomitable human spirit.
Survivor *survivors;

// The number of survivors, a testament to the endurance of the human race.
int num_survivors = 0;

// Recovering the index, a beacon of hope in the desolate wasteland.
void read_index() {
    FILE *index_file = fopen("index.txt", "r");
    if (!index_file) {
        printf("Index file is buried in the sands of time.\n");
        return;
    }

    int index_size;
    fscanf(index_file, "%d", &index_size);

    index = malloc(sizeof(IndexEntry) * index_size);

    for (int i = 0; i < index_size; i++) {
        fscanf(index_file, "%d %s %s %d", &index[i].index, &index[i].survivor->name, &index[i].survivor->address, &index[i].survivor->age);
    }

    fclose(index_file);
}

// Retrieving the survivors, a candlelight in the darkness.
void read_survivors() {
    FILE *survivors_file = fopen("survivors.txt", "r");
    if (!survivors_file) {
        printf("Survivors file is lost to the ages.\n");
        return;
    }

    fscanf(survivors_file, "%d", &num_survivors);

    survivors = malloc(sizeof(Survivor) * num_survivors);

    for (int i = 0; i < num_survivors; i++) {
        survivors[i].name = malloc(100);
        survivors[i].address = malloc(100);

        fscanf(survivors_file, "%s %s %d", survivors[i].name, survivors[i].address, &survivors[i].age);
    }

    fclose(survivors_file);
}

// Locating a survivor in the ravaged index, a beacon in the wasteland.
Survivor *find_survivor(char *name) {
    for (int i = 0; i < num_survivors; i++) {
        if (strcmp(index[i].survivor->name, name) == 0) {
            return index[i].survivor;
        }
    }

    return NULL;
}

// A testament to the resilience of humanity, the survivors' names and ages.
void print_survivors() {
    for (int i = 0; i < num_survivors; i++) {
        printf("%s, %d\n", survivors[i].name, survivors[i].age);
    }
}

int main() {
    // The tattered remains of a database, the foundation of our hope.
    read_index();
    read_survivors();

    // A glimmer of light in the charred wreckage, a survivor amidst the ruins.
    Survivor *survivor = find_survivor("Emily Jones");

    // The echo of a lost soul, carried through the ruins of time.
    if (survivor) {
        printf("Survivor found: %s, age: %d, address: %s\n", survivor->name, survivor->age, survivor->address);
    } else {
        printf("Survivor not found.\n");
    }

    // A beacon of hope in the desolate wasteland, the undying spirit of humanity.
    print_survivors();
    return 0;
}