//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNE_LENGTH 1000
#define MAX_FORTUNE_COUNT 100

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNE_COUNT];
int fortuneCount;

void generateFortune(Fortune* fortune) {
    const char* nouns[] = {"love", "money", "success", "health", "happiness"};
    const char* verbs[] = {"will come", "awaits", "is near", "is in your future"};
    const char* articles[] = {"the", "a", "an"};

    srand(time(NULL));
    int nounIndex = rand() % 5;
    int verbIndex = rand() % 4;
    int articleIndex = rand() % 3;

    snprintf(fortune->text, MAX_FORTUNE_LENGTH, "%s %s %s %s.", articles[articleIndex], nouns[nounIndex], verbs[verbIndex], nouns[nounIndex]);
    fortune->length = strlen(fortune->text);
}

void printFortune(Fortune* fortune) {
    printf("%s\n", fortune->text);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_FORTUNE_COUNT; ++i) {
        generateFortune(&fortunes[i]);
        ++fortuneCount;
    }

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("How many fortunes would you like to hear? ");
        scanf("%d", &choice);
    } while (choice <= 0 || choice > fortuneCount);

    for (int i = 0; i < choice; ++i) {
        int index = rand() % fortuneCount;
        printFortune(&fortunes[index]);
    }

    return 0;
}