//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Character {
    char name[50];
    char family[50];
    int loveScore;
} Character;

void initializeCharacters(Character *romeo, Character *juliet) {
    strcpy(romeo->name, "Romeo Montague");
    strcpy(romeo->family, "Montague");
    romeo->loveScore = 0;

    strcpy(juliet->name, "Juliet Capulet");
    strcpy(juliet->family, "Capulet");
    juliet->loveScore = 0;
}

void expressLove(Character *lovers) {
    printf("%s magically sees %s and their love score increases!\n", lovers->name, (strcmp(lovers->family, "Montague") == 0) ? "Juliet Capulet" : "Romeo Montague");
    lovers->loveScore += 10;
}

void fate(Character *romeo, Character *juliet) {
    printf("Ah, the fate of our star-crossed lovers...\n");
    if (romeo->loveScore > 15 && juliet->loveScore > 15) {
        printf("%s and %s are destined to be together!\n", romeo->name, juliet->name);
    } else {
        printf("Alas! Their families feud has torn them apart!\n");
    }
}

void lament(Character *character) {
    printf("%s laments their tragic fate, longing for lost love.\n", character->name);
}

void familyFeud(Character *romeo, Character *juliet) {
    printf("The deadly feud between %s and %s destroys any chance of unity.\n", romeo->family, juliet->family);
}

int main() {
    Character romeo;
    Character juliet;

    initializeCharacters(&romeo, &juliet);

    printf("In fair Verona, where we lay our scene,\n");
    printf("Two households, both alike in dignity,\n");
    printf("%s and %s, forever at odds!\n\n", romeo.family, juliet.family);

    expressLove(&romeo);
    expressLove(&juliet);

    printf("%s's love score is now %d.\n", romeo.name, romeo.loveScore);
    printf("%s's love score is now %d.\n\n", juliet.name, juliet.loveScore);

    familyFeud(&romeo, &juliet);
    fate(&romeo, &juliet);

    lament(&romeo);
    lament(&juliet);

    printf("\nAs the sun sets over the fair city of Verona, love remains but a fleeting shadow...\n");

    return 0;
}