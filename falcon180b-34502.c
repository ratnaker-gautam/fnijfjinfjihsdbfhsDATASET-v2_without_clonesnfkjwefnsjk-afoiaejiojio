//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define NUM_FORTUNES 100

struct fortune {
    char text[80];
    int length;
};

void generate_fortunes(struct fortune fortunes[NUM_FORTUNES]) {
    int i;
    for (i = 0; i < NUM_FORTUNES; i++) {
        fortunes[i].length = rand() % 80 + 1;
        sprintf(fortunes[i].text, "Your future is %s", "bright");
    }
}

void print_fortune(struct fortune fortune) {
    int j;
    for (j = 0; j < fortune.length; j++) {
        printf("%c", fortune.text[j]);
        usleep(100000);
    }
    printf("\n");
}

int main() {
    struct fortune fortunes[NUM_FORTUNES];
    generate_fortunes(fortunes);
    int choice;
    srand(time(NULL));
    while (1) {
        printf("Enter your choice (1-%d): ", NUM_FORTUNES);
        scanf("%d", &choice);
        if (choice >= 1 && choice <= NUM_FORTUNES) {
            print_fortune(fortunes[choice - 1]);
        } else {
            printf("Invalid choice.\n");
        }
        printf("Press ENTER to continue...\n");
        char ch;
        scanf("%c", &ch);
        if (ch == '\n')
            continue;
        else
            break;
    }
    return 0;
}