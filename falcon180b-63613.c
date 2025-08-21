//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 100

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int length;
} Fortune;

void generate_fortunes(Fortune fortunes[MAX_FORTUNES]) {
    int i;
    for (i = 0; i < MAX_FORTUNES; ++i) {
        fortunes[i].length = rand() % MAX_FORTUNE_LENGTH + 1;
        fortunes[i].text[0] = '\0';
        int j;
        for (j = 0; j < fortunes[i].length; ++j) {
            int c = rand() % 26 + 'a';
            if (c > 'z') {
                c = 'a';
            }
            fortunes[i].text[j] = c;
        }
        fortunes[i].text[fortunes[i].length] = '\0';
    }
}

void print_fortune(Fortune fortune) {
    printf("Your fortune is:\n");
    printf("\"%s\"\n", fortune.text);
}

int main() {
    srand(time(NULL));
    Fortune fortunes[MAX_FORTUNES];
    generate_fortunes(fortunes);
    int choice;
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Please choose a fortune:\n");
    int i;
    for (i = 0; i < MAX_FORTUNES; ++i) {
        printf("%d. ", i + 1);
        print_fortune(fortunes[i]);
    }
    printf("0. Exit\n");
    scanf("%d", &choice);
    if (choice == 0) {
        exit(0);
    } else if (choice > 0 && choice <= MAX_FORTUNES) {
        print_fortune(fortunes[choice - 1]);
    } else {
        printf("Invalid choice.\n");
    }
    return 0;
}