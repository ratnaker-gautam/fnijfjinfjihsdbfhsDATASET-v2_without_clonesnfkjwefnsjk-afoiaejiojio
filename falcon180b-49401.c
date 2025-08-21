//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

struct fortune {
    char text[MAX_FORTUNE_LENGTH];
};

void generate_fortunes(struct fortune fortunes[MAX_FORTUNES]) {
    int i;
    srand(time(NULL));

    for (i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i].text[0] = '\0';
        int fortune_length = rand() % MAX_FORTUNE_LENGTH + 1;
        int j;
        for (j = 0; j < fortune_length; j++) {
            char c = rand() % 26 + 'a';
            if (c > 'z') {
                c = rand() % 26 + 'A';
            }
            fortunes[i].text[j] = c;
        }
        fortunes[i].text[fortune_length] = '\0';
    }
}

void print_fortune(struct fortune fortune) {
    printf("Your fortune is: %s\n", fortune.text);
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];
    generate_fortunes(fortunes);

    int choice;
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("How many fortunes would you like to hear? ");
    scanf("%d", &choice);

    if (choice > MAX_FORTUNES || choice <= 0) {
        printf("Invalid choice. Hearing one fortune.\n");
        choice = 1;
    }

    int i;
    for (i = 0; i < choice; i++) {
        print_fortune(fortunes[i]);
    }

    return 0;
}