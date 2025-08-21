//MISTRAL-7B DATASET v1.0 Category: Expense Tracker ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CASES 10
#define MAX_CLUES 10

typedef struct {
    char name[50];
    float amount;
    char description[100];
} Clue;

typedef struct {
    char name[50];
    Clue clues[MAX_CLUES];
    int num_clues;
} Case;

Case cases[MAX_CASES];
int num_cases = 0;

void add_clue(Case *case_ptr, float amount, const char *description) {
    if (case_ptr->num_clues >= MAX_CLUES) {
        printf("Error: Max number of clues reached.\n");
        return;
    }

    case_ptr->clues[case_ptr->num_clues].amount = amount;
    strcpy(case_ptr->clues[case_ptr->num_clues].description, description);
    case_ptr->num_clues++;
}

void print_case(const Case *case_ptr) {
    printf("\nCase: %s\n", case_ptr->name);
    printf("Clues:\n");

    for (int i = 0; i < case_ptr->num_clues; i++) {
        printf("%.2f: %s\n", case_ptr->clues[i].amount, case_ptr->clues[i].description);
    }

    float total = 0.0;
    for (int i = 0; i < case_ptr->num_clues; i++) {
        total += case_ptr->clues[i].amount;
    }

    printf("\nTotal Expenses: %.2f\n", total);
}

void create_case(const char *name) {
    if (num_cases >= MAX_CASES) {
        printf("Error: Max number of cases reached.\n");
        return;
    }

    strcpy(cases[num_cases].name, name);
    cases[num_cases].num_clues = 0;
    num_cases++;
}

int main() {
    create_case("Study at Baker Street");
    create_case("Investigation at 221B");

    add_clue(&cases[0], 50.0, "Tea for Dr. Watson");
    add_clue(&cases[0], 20.0, "Newspaper");
    add_clue(&cases[0], 10.0, "Gaslight");

    add_clue(&cases[1], 150.0, "New Client Fee");
    add_clue(&cases[1], 50.0, "Train Ticket");
    add_clue(&cases[1], 30.0, "Taxi Fare");

    print_case(&cases[0]);
    print_case(&cases[1]);

    return 0;
}