//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 1000
#define MAX_NAMES 100

typedef struct {
    char name[MAX_NAMES];
    int index;
} Name;

void generate_name(char* name) {
    int i = 0;
    while (i < MAX_NAMES - 1) {
        name[i] = 'a' + rand() % 26;
        i++;
    }
    name[i] = '\0';
}

int main() {
    srand(time(NULL));

    Name* names = malloc(MAX_NAMES * sizeof(Name));

    int num_names = 0;

    while (num_names < MAX_NAMES) {
        char name[MAX_NAMES];
        generate_name(name);

        int found = 0;
        for (int i = 0; i < num_names; i++) {
            if (strcmp(names[i].name, name) == 0) {
                found = 1;
                break;
            }
        }

        if (!found) {
            names[num_names].index = num_names;
            strcpy(names[num_names].name, name);
            num_names++;
        }
    }

    char conspiracy[MAX_CONSPIRACY_LENGTH];
    strcpy(conspiracy, "The government is hiding the truth about ");

    int index = rand() % MAX_NAMES;
    strcat(conspiracy, names[index].name);

    printf("%s\n", conspiracy);

    free(names);

    return 0;
}