//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_CASES 100

typedef struct {
    char name[MAX_NAME_LEN];
    int case_num;
    char *details;
} Case;

Case cases[MAX_CASES];
int num_cases = 0;

void add_case(char *name, int case_num, char *details) {
    if (num_cases >= MAX_CASES) {
        printf("Error: Too many cases. Cannot add more.\n");
        return;
    }

    strcpy(cases[num_cases].name, name);
    cases[num_cases].case_num = case_num;
    cases[num_cases].details = strdup(details);

    num_cases++;
}

void print_cases() {
    printf("Cases:\n");
    for (int i = 0; i < num_cases; i++) {
        printf("%d. %s - %s\n", i+1, cases[i].name, cases[i].details);
    }
}

void solve_case(int case_num) {
    for (int i = 0; i < num_cases; i++) {
        if (cases[i].case_num == case_num) {
            printf("Solving case %d: %s\n", case_num, cases[i].details);
            free(cases[i].details);
            cases[i].details = NULL;
            break;
        }
    }
}

int main() {
    add_case("The Adventure of the Speckled Band", 1, "A young woman asks Holmes for help regarding the strange behaviour of her sister and the mysterious death of her sister's fiancé.");
    add_case("The Adventure of the Engineer's Thumb", 2, "A hydraulic engineer seeks Holmes' help after his thumb is severed and his employer goes missing.");
    add_case("The Adventure of the Noble Bachelor", 3, "Lord St. Simon seeks Holmes' help when his bride disappears on their wedding day.");

    print_cases();

    int choice;
    while (1) {
        printf("\nEnter your choice:\n");
        printf("1. Print cases\n");
        printf("2. Solve a case\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            print_cases();
            break;
        case 2:
            printf("Enter case number: ");
            int case_num;
            scanf("%d", &case_num);
            solve_case(case_num);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}