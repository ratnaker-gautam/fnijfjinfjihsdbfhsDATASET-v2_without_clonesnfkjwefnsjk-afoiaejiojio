//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_FORTUNES 100
#define MAX_LEN_FORTUNE 80

typedef struct {
    char text[MAX_LEN_FORTUNE];
    int probability;
} Fortune;

void generate_fortunes(Fortune fortunes[], int num_fortunes) {
    int i;
    for (i = 0; i < num_fortunes; i++) {
        fortunes[i].probability = rand() % 100;
        switch (fortunes[i].probability) {
            case 0:
                strcpy(fortunes[i].text, "You will have a great day!");
                break;
            case 1:
                strcpy(fortunes[i].text, "Something good will happen to you today!");
                break;
            case 2:
                strcpy(fortunes[i].text, "You will meet someone new today!");
                break;
            case 3:
                strcpy(fortunes[i].text, "You will receive good news today!");
                break;
            case 4:
                strcpy(fortunes[i].text, "You will find something you lost today!");
                break;
            case 5:
                strcpy(fortunes[i].text, "You will be successful in your endeavors today!");
                break;
            case 6:
                strcpy(fortunes[i].text, "You will have a lucky day today!");
                break;
            case 7:
                strcpy(fortunes[i].text, "You will have a great opportunity today!");
                break;
            case 8:
                strcpy(fortunes[i].text, "You will have a day filled with laughter and joy!");
                break;
            case 9:
                strcpy(fortunes[i].text, "You will have a day filled with love and happiness!");
                break;
            default:
                strcpy(fortunes[i].text, "Your future is uncertain...");
                break;
        }
    }
}

void print_fortune(Fortune fortune) {
    printf("Your fortune: %s\n", fortune.text);
}

int main() {
    srand(time(NULL));
    Fortune fortunes[MAX_NUM_FORTUNES];
    int num_fortunes = rand() % MAX_NUM_FORTUNES + 1;
    generate_fortunes(fortunes, num_fortunes);
    int choice;
    printf("How many fortunes do you want to hear? ");
    scanf("%d", &choice);
    if (choice > num_fortunes) {
        printf("Sorry, there are only %d fortunes available.\n", num_fortunes);
    } else {
        int i;
        for (i = 0; i < choice; i++) {
            print_fortune(fortunes[i]);
        }
    }
    return 0;
}