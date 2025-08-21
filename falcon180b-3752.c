//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_VIRUS_COUNT 100
#define MAX_VIRUS_NAME_LENGTH 50

typedef struct {
    char name[MAX_VIRUS_NAME_LENGTH];
    bool is_active;
} Virus;

int virus_count = 0;
Virus viruses[MAX_VIRUS_COUNT];

void add_virus(char* name) {
    if (virus_count >= MAX_VIRUS_COUNT) {
        printf("Error: Maximum virus count reached!\n");
        return;
    }

    strcpy(viruses[virus_count].name, name);
    viruses[virus_count].is_active = false;

    virus_count++;
}

void activate_virus(int index) {
    if (index < 0 || index >= virus_count) {
        printf("Error: Invalid virus index!\n");
        return;
    }

    viruses[index].is_active = true;
}

void deactivate_virus(int index) {
    if (index < 0 || index >= virus_count) {
        printf("Error: Invalid virus index!\n");
        return;
    }

    viruses[index].is_active = false;
}

void list_viruses() {
    printf("Viruses:\n");

    for (int i = 0; i < virus_count; i++) {
        if (viruses[i].is_active) {
            printf("* %s\n", viruses[i].name);
        } else {
            printf("- %s\n", viruses[i].name);
        }
    }
}

int main() {
    add_virus("WannaCry");
    add_virus("Petya");
    add_virus("Locky");

    activate_virus(0);

    list_viruses();

    deactivate_virus(0);

    list_viruses();

    return 0;
}