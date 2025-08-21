//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 100
#define MAX_FORTUNE_LENGTH 100

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int length;
} Fortune;

int main() {
    srand(time(NULL));
    Fortune fortunes[NUM_FORTUNES];
    int num_generated_fortunes = 0;

    while (num_generated_fortunes < NUM_FORTUNES) {
        Fortune new_fortune;
        new_fortune.length = rand() % (MAX_FORTUNE_LENGTH - 5) + 5;
        for (int i = 0; i < new_fortune.length; i++) {
            new_fortune.text[i] = rand() % 26 + 'a';
        }
        new_fortune.text[new_fortune.length] = '\0';
        int is_duplicate = 0;
        for (int i = 0; i < num_generated_fortunes; i++) {
            if (strcmp(fortunes[i].text, new_fortune.text) == 0) {
                is_duplicate = 1;
                break;
            }
        }
        if (!is_duplicate) {
            fortunes[num_generated_fortunes] = new_fortune;
            num_generated_fortunes++;
        }
    }

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a number between 1 and %d:\n", NUM_FORTUNES);
        scanf("%d", &choice);
        if (choice < 1 || choice > NUM_FORTUNES) {
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice < 1 || choice > NUM_FORTUNES);

    printf("Your fortune:\n%s\n", fortunes[choice - 1].text);

    return 0;
}