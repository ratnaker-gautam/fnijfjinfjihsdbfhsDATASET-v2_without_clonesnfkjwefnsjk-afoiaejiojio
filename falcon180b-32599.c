//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_CONSPIRACY_LENGTH 100
#define MAX_CONSPIRATORS 10
#define MAX_EVIDENCE_LENGTH 50

typedef struct {
    char name[MAX_CONSPIRACY_LENGTH];
    int motive;
    int evidence_count;
    char *evidence[MAX_EVIDENCE_LENGTH];
} Conspirator;

void generate_conspirator(Conspirator *conspirator) {
    char first_name[MAX_CONSPIRACY_LENGTH];
    char last_name[MAX_CONSPIRACY_LENGTH];
    char motive_str[MAX_CONSPIRACY_LENGTH];
    char evidence_str[MAX_EVIDENCE_LENGTH];

    strcpy(first_name, "Lord ");
    strcpy(last_name, "Capulet");
    sprintf(motive_str, "To restore the Capulet family's honor");
    strcpy(evidence_str, "A secret meeting with Tybalt");

    strcpy(conspirator->name, first_name);
    strcat(conspirator->name, " ");
    strcat(conspirator->name, last_name);
    conspirator->motive = atoi(motive_str);
    strcpy(conspirator->evidence[0], evidence_str);
    conspirator->evidence_count = 1;
}

void generate_conspirators(Conspirator conspirators[], int count) {
    for (int i = 0; i < count; i++) {
        generate_conspirator(&conspirators[i]);
    }
}

void print_conspirator(const Conspirator *conspirator) {
    printf("Name: %s\n", conspirator->name);
    printf("Motive: %s\n", conspirator->motive == 1? "Love" : "Power");
    printf("Evidence:");
    for (int i = 0; i < conspirator->evidence_count; i++) {
        printf(" %s", conspirator->evidence[i]);
    }
    printf("\n");
}

void print_conspirators(const Conspirator conspirators[], int count) {
    for (int i = 0; i < count; i++) {
        print_conspirator(&conspirators[i]);
    }
}

int main() {
    srand(time(NULL));

    Conspirator conspirators[MAX_CONSPIRATORS];
    int conspirator_count = rand() % MAX_CONSPIRATORS + 1;

    generate_conspirators(conspirators, conspirator_count);

    printf("The Capulet-Montague Conspiracy\n");
    printf("-----------------------------\n");

    for (int i = 0; i < conspirator_count; i++) {
        print_conspirator(&conspirators[i]);
    }

    return 0;
}