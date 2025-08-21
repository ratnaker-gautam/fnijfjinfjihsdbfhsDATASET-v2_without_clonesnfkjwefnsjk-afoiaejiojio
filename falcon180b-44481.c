//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100

// Struct to hold a fortune
typedef struct {
    char text[80];
    int length;
} Fortune;

// Function prototypes
void generateFortunes(Fortune fortunes[]);
void printFortune(Fortune fortune);

int main() {
    Fortune fortunes[MAX_FORTUNES];
    generateFortunes(fortunes);

    int choice;
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Choose your fortune:\n");

    for (int i = 0; i < MAX_FORTUNES; i++) {
        printf("%d. %s\n", i+1, fortunes[i].text);
    }

    scanf("%d", &choice);

    if (choice >= 1 && choice <= MAX_FORTUNES) {
        printFortune(fortunes[choice-1]);
    } else {
        printf("Invalid choice.\n");
    }

    return 0;
}

// Generates random medieval-style fortunes
void generateFortunes(Fortune fortunes[]) {
    const char* nouns[] = {"kingdom", "castle", "knight", "dragon", "sword", "princess", "treasure", "jester", "unicorn", "wizard"};
    const char* verbs[] = {"shall conquer", "shall find", "shall slay", "shall befriend", "shall discover", "shall marry", "shall amass", "shall entertain", "shall ride", "shall master"};
    const char* articles[] = {"the", "a", "an"};

    srand(time(NULL));

    for (int i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i].length = 0;

        int nounIndex = rand() % sizeof(nouns) / sizeof(nouns[0]);
        int verbIndex = rand() % sizeof(verbs) / sizeof(verbs[0]);
        int articleIndex = rand() % sizeof(articles) / sizeof(articles[0]);

        strcat(fortunes[i].text, articles[articleIndex]);
        strcat(fortunes[i].text, " ");
        strcat(fortunes[i].text, nouns[nounIndex]);
        strcat(fortunes[i].text, " ");
        strcat(fortunes[i].text, verbs[verbIndex]);
        strcat(fortunes[i].text, "!");

        fortunes[i].length = strlen(fortunes[i].text);
    }
}

// Prints a fortune to the console
void printFortune(Fortune fortune) {
    printf("In days of yore, it was foretold:\n");
    printf("%s\n", fortune.text);
}