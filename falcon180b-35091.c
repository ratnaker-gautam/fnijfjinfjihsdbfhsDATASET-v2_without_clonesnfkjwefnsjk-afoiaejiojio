//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 100

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int length;
} Fortune;

void generate_fortunes(Fortune fortunes[], int count) {
    int i;
    for (i = 0; i < count; i++) {
        fortunes[i].length = rand() % MAX_FORTUNE_LENGTH + 1;
        fortunes[i].text[0] = '\0';
        int j;
        for (j = 0; j < fortunes[i].length; j++) {
            fortunes[i].text[j] = 'a' + rand() % 26;
        }
    }
}

int main() {
    srand(time(NULL));

    Fortune fortunes[MAX_FORTUNES];
    generate_fortunes(fortunes, MAX_FORTUNES);

    int choice;
    while (1) {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose an option:\n");
        printf("1. Get a fortune\n");
        printf("2. Exit\n");
        scanf("%d", &choice);

        if (choice == 1) {
            int index = rand() % MAX_FORTUNES;
            printf("Your fortune: %s\n", fortunes[index].text);
        } else if (choice == 2) {
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}