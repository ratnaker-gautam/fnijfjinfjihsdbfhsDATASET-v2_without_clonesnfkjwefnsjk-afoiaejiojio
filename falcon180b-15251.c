//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int age;
} Person;

void surrealist_metadata_extractor(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    Person *people = malloc(sizeof(Person));
    int count = 0;

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *name_start = strstr(line, "Name:");
        if (name_start!= NULL) {
            char *name_end = strstr(name_start, "\n");
            if (name_end!= NULL) {
                *name_end = '\0';
                people[count].name = strdup(name_start + 6);
            }
        }

        char *age_start = strstr(line, "Age:");
        if (age_start!= NULL) {
            char *age_end = strstr(age_start, "\n");
            if (age_end!= NULL) {
                *age_end = '\0';
                people[count].age = atoi(age_start + 5);
            }
        }

        count++;
    }

    fclose(file);

    printf("Surrealist Metadata Extractor Results:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Age: %d\n", people[i].name, people[i].age);
    }

    free(people);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <metadata_file>\n", argv[0]);
        exit(1);
    }

    surrealist_metadata_extractor(argv[1]);

    return 0;
}