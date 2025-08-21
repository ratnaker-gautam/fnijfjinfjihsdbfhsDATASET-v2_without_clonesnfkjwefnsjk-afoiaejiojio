//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FORTUNE_COUNT 100

typedef struct {
    char *text;
    char *interpretation;
} fortune_t;

fortune_t fortunes[FORTUNE_COUNT] = {
    {"You will meet a tall, dark stranger.", "A romantic encounter is in your future."},
    {"A financial windfall is coming your way.", "Expect unexpected wealth."},
    {"Beware of false friends.", "Someone close to you may betray you."},
    {"You will travel to exotic places.", "Adventure awaits you in far-off lands."},
    {"Your hard work will pay off.", "Success is within reach."},
    {"A new opportunity will present itself.", "Be open to change."},
    {"You will experience good health.", "Well-being is yours."},
    {"A message from the beyond will reach you.", "Pay attention to signs from the spirit world."},
    {"A lost item will be found.", "What was once lost will be yours again."},
    {"You will receive an unexpected gift.", "A surprise awaits you."}
};

void print_fortune(fortune_t *fortune) {
    printf("%s\n", fortune->text);
    printf("Interpretation: %s\n\n", fortune->interpretation);
}

int main() {
    srand(time(NULL));

    int choice;

    printf("Welcome to the Automated Fortune Teller!\n\n");

    while(1) {
        printf("Please choose a fortune:\n");
        for(int i=0; i<FORTUNE_COUNT; i++) {
            printf("%d. %s\n", i+1, fortunes[i].text);
        }
        printf("0. Exit\n");
        scanf("%d", &choice);

        if(choice == 0) {
            break;
        } else if(choice > 0 && choice <= FORTUNE_COUNT) {
            print_fortune(&fortunes[choice-1]);
        } else {
            printf("Invalid choice.\n\n");
        }
    }

    return 0;
}