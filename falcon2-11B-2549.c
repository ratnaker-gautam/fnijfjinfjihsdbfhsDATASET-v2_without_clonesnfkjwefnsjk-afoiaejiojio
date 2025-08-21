//Falcon2-11B DATASET v1.0 Category: Periodic Table Quiz ; Style: creative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
    char element[10];
    int element_index = 0;
    int score = 0;
    int user_answer = 0;

    printf("Welcome to the Periodic Table Quiz!\n\n");
    printf("Enter the element you want to test: ");
    fgets(element, sizeof(element), stdin);
    element[strcspn(element, "\n")] = '\0';

    if (strcmp(element, "H") == 0) {
        printf("Hydrogen is a non-metal.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: H\n");
        printf("Atomic number: 1\n");
        printf("Atomic weight: 1.00794 u\n");
        printf("Group: 1\n");
        printf("Period: 1\n");
    } else if (strcmp(element, "He") == 0) {
        printf("Helium is a noble gas.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: He\n");
        printf("Atomic number: 2\n");
        printf("Atomic weight: 4.002602 u\n");
        printf("Group: 18\n");
        printf("Period: 2\n");
    } else if (strcmp(element, "Li") == 0) {
        printf("Lithium is a metal.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: Li\n");
        printf("Atomic number: 3\n");
        printf("Atomic weight: 6.941 u\n");
        printf("Group: 1\n");
        printf("Period: 2\n");
    } else if (strcmp(element, "Be") == 0) {
        printf("Beryllium is a metal.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: Be\n");
        printf("Atomic number: 4\n");
        printf("Atomic weight: 9.012 u\n");
        printf("Group: 2\n");
        printf("Period: 2\n");
    } else if (strcmp(element, "B") == 0) {
        printf("Boron is a non-metal.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: B\n");
        printf("Atomic number: 5\n");
        printf("Atomic weight: 10.811 u\n");
        printf("Group: 13\n");
        printf("Period: 2\n");
    } else if (strcmp(element, "C") == 0) {
        printf("Carbon is a non-metal.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: C\n");
        printf("Atomic number: 6\n");
        printf("Atomic weight: 12.011 u\n");
        printf("Group: 14\n");
        printf("Period: 2\n");
    } else if (strcmp(element, "N") == 0) {
        printf("Nitrogen is a non-metal.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: N\n");
        printf("Atomic number: 7\n");
        printf("Atomic weight: 14.0067 u\n");
        printf("Group: 15\n");
        printf("Period: 2\n");
    } else if (strcmp(element, "O") == 0) {
        printf("Oxygen is a non-metal.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: O\n");
        printf("Atomic number: 8\n");
        printf("Atomic weight: 15.9994 u\n");
        printf("Group: 16\n");
        printf("Period: 2\n");
    } else if (strcmp(element, "F") == 0) {
        printf("Fluorine is a non-metal.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: F\n");
        printf("Atomic number: 9\n");
        printf("Atomic weight: 18.998403 u\n");
        printf("Group: 17\n");
        printf("Period: 2\n");
    } else if (strcmp(element, "Ne") == 0) {
        printf("Neon is a noble gas.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: Ne\n");
        printf("Atomic number: 10\n");
        printf("Atomic weight: 20.1797 u\n");
        printf("Group: 18\n");
        printf("Period: 2\n");
    } else if (strcmp(element, "Na") == 0) {
        printf("Sodium is a metal.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: Na\n");
        printf("Atomic number: 11\n");
        printf("Atomic weight: 22.989769 u\n");
        printf("Group: 1\n");
        printf("Period: 2\n");
    } else if (strcmp(element, "Mg") == 0) {
        printf("Magnesium is a metal.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: Mg\n");
        printf("Atomic number: 12\n");
        printf("Atomic weight: 24.3050 u\n");
        printf("Group: 2\n");
        printf("Period: 2\n");
    } else if (strcmp(element, "Al") == 0) {
        printf("Aluminum is a metal.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: Al\n");
        printf("Atomic number: 13\n");
        printf("Atomic weight: 26.981538 u\n");
        printf("Group: 3\n");
        printf("Period: 2\n");
    } else if (strcmp(element, "Si") == 0) {
        printf("Silicon is a metalloid.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: Si\n");
        printf("Atomic number: 14\n");
        printf("Atomic weight: 28.0855 u\n");
        printf("Group: 14\n");
        printf("Period: 2\n");
    } else if (strcmp(element, "P") == 0) {
        printf("Phosphorus is a non-metal.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: P\n");
        printf("Atomic number: 15\n");
        printf("Atomic weight: 30.973762 u\n");
        printf("Group: 15\n");
        printf("Period: 2\n");
    } else if (strcmp(element, "S") == 0) {
        printf("Sulfur is a non-metal.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: S\n");
        printf("Atomic number: 16\n");
        printf("Atomic weight: 32.065 u\n");
        printf("Group: 16\n");
        printf("Period: 2\n");
    } else if (strcmp(element, "Cl") == 0) {
        printf("Chlorine is a non-metal.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: Cl\n");
        printf("Atomic number: 17\n");
        printf("Atomic weight: 35.453 u\n");
        printf("Group: 17\n");
        printf("Period: 2\n");
    } else if (strcmp(element, "Ar") == 0) {
        printf("Argon is a noble gas.\n");
        printf("Element: %c\n", element[0]);
        printf("Symbol: Ar\n");
        printf("Atomic number: 18\n");
        printf("Atomic weight: 39.948 u\n");
        printf("Group: 18\n");
        printf("Period: 2\n");
    } else {
        printf("Invalid element!\n");
    }

    printf("Your score is: %d\n\n", score);

    return 0;
}