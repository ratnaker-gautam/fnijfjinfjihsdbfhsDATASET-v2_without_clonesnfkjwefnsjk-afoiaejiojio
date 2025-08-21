//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FORTUNES 10
#define FORTUNE_LENGTH 100

typedef struct Fortune {
    char description[FORTUNE_LENGTH];
} Fortune;

void generateFortune(Fortune* fortune) {
    char* const subjects[5] = {"the moon", "the stars", "the wind", "the sea", "the fire"};
    char* const verbs[5] = {"whispers", "sings", "dances", "sparks", "roars"};
    char* const objects[5] = {"secrets", "dreams", "answers", "wishes", "mysteries"};

    int subjectIndex = rand() % 5;
    int verbIndex = rand() % 5;
    int objectIndex = rand() % 5;

    strcpy(fortune->description, "Once upon a time, ");
    strcat(fortune->description, subjects[subjectIndex]);
    strcat(fortune->description, " ");
    strcat(fortune->description, verbs[verbIndex]);
    strcat(fortune->description, " and revealed to me: ");
    strcat(fortune->description, objects[objectIndex]);
    strcat(fortune->description, ".");
}

int main() {
    srand(time(NULL));

    Fortune fortunes[MAX_FORTUNES];

    for (int i = 0; i < MAX_FORTUNES; i++) {
        generateFortune(&fortunes[i]);
    }

    int choice;
    printf("Welcome, brave soul, to the Automated Fortune Teller!\n");
    printf("Please choose a fortune from the following list:\n");

    for (int i = 0; i < MAX_FORTUNES; i++) {
        printf("%d. %s\n", i + 1, fortunes[i].description);
    }

    printf("Enter your choice: ");
    scanf("%d", &choice);

    if (choice > 0 && choice <= MAX_FORTUNES) {
        printf("\n%s\n", fortunes[choice - 1].description);
    } else {
        printf("Invalid choice. Try again.\n");
    }

    return 0;
}