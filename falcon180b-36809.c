//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LEN 100

typedef struct {
    char text[MAX_FORTUNE_LEN];
} Fortune;

void generate_fortunes(Fortune fortunes[], int num_fortunes) {
    int i;
    for (i = 0; i < num_fortunes; i++) {
        fortunes[i].text[0] = '\0';
        int len = rand() % (MAX_FORTUNE_LEN - 1) + 1;
        int j;
        for (j = 0; j < len; j++) {
            int c = rand() % 26 + 'a';
            if (j == 0 || j == len - 1) {
                c = rand() % 26 + 'A';
            }
            fortunes[i].text[j] = c;
        }
        fortunes[i].text[len] = '\0';
    }
}

int main() {
    srand(time(NULL));
    Fortune fortunes[MAX_FORTUNES];
    generate_fortunes(fortunes, MAX_FORTUNES);
    int num_fortunes = MAX_FORTUNES;
    int choice;

    while (1) {
        printf("Enter your choice (0 to quit): ");
        scanf("%d", &choice);
        if (choice == 0) {
            break;
        }
        if (choice < 0 || choice >= num_fortunes) {
            printf("Invalid choice.\n");
        } else {
            printf("Your fortune: %s\n", fortunes[choice].text);
        }
    }

    return 0;
}