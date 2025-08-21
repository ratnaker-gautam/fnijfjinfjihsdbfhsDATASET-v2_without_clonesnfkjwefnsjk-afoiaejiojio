//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 50

struct fortune {
    char text[100];
};

void generate_fortunes(struct fortune fortunes[]) {
    int i;
    for (i = 0; i < NUM_FORTUNES; i++) {
        fortunes[i].text[0] = '\0';
        int len = rand() % 100 + 1;
        int j;
        for (j = 0; j < len; j++) {
            int c = rand() % 26 + 'a';
            if (c >= 'a' && c <= 'z') {
                fortunes[i].text[j] = c;
            } else {
                j--;
            }
        }
        fortunes[i].text[len] = '\0';
    }
}

int main() {
    struct fortune fortunes[NUM_FORTUNES];
    generate_fortunes(fortunes);

    int choice;
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("I will tell you %d fortunes.\n", NUM_FORTUNES);

    srand(time(NULL));
    int index = rand() % NUM_FORTUNES;
    printf("%s\n", fortunes[index].text);

    while (1) {
        printf("\nDo you want another fortune? (y/n): ");
        scanf("%s", &choice);

        if (choice == 'y' || choice == 'Y') {
            index = (index + 1) % NUM_FORTUNES;
            printf("%s\n", fortunes[index].text);
        } else {
            break;
        }
    }

    return 0;
}