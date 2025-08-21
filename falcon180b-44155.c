//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 50
#define MAX_FORTUNE_LENGTH 80

struct fortune {
    char text[MAX_FORTUNE_LENGTH];
};

void generateFortunes() {
    struct fortune fortunes[MAX_FORTUNES];
    int i;

    for (i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i].text[0] = '\0';
    }

    strcpy(fortunes[0].text, "You will meet someone special today.");
    strcpy(fortunes[1].text, "A great opportunity is coming your way.");
    strcpy(fortunes[2].text, "Your hard work will pay off soon.");
    strcpy(fortunes[3].text, "You will receive unexpected good news.");
    strcpy(fortunes[4].text, "Success is within your reach.");
    strcpy(fortunes[5].text, "Your future looks bright.");
    strcpy(fortunes[6].text, "You will overcome any obstacles in your path.");
    strcpy(fortunes[7].text, "Your dreams will come true.");
    strcpy(fortunes[8].text, "You will find happiness in unexpected places.");
    strcpy(fortunes[9].text, "Your creativity will be rewarded.");

    srand(time(NULL));
    for (i = 10; i < MAX_FORTUNES; i++) {
        int length = rand() % MAX_FORTUNE_LENGTH + 1;
        char *adjective = "amazing";
        char *noun = "future";
        char *verb = "awaits";
        char *article = "an";

        if (rand() % 2 == 0) {
            adjective = "incredible";
        } else if (rand() % 3 == 0) {
            noun = "destiny";
        } else if (rand() % 4 == 0) {
            verb = "holds";
        } else if (rand() % 5 == 0) {
            article = "the";
        }

        sprintf(fortunes[i].text, "%s %s %s %s %s.", article, adjective, noun, verb, "for you!");
    }
}

void printFortune(struct fortune fortune) {
    printf("%s\n", fortune.text);
}

int main() {
    struct fortune fortune;

    generateFortunes();

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Press Enter to receive your fortune...\n");
    fgets(fortune.text, MAX_FORTUNE_LENGTH, stdin);

    printFortune(fortune);

    return 0;
}