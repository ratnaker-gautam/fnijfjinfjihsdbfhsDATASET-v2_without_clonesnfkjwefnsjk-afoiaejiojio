//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Cryptic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAX_FORTUNE 100
#define MAX_LENGTH 80

typedef struct {
    char text[MAX_LENGTH];
    int length;
} fortune;

void init_fortunes(fortune fortunes[MAX_FORTUNE]) {
    int i;
    for(i = 0; i < MAX_FORTUNE; i++) {
        fortunes[i].length = 0;
    }
}

void add_fortune(fortune fortunes[MAX_FORTUNE], char* text) {
    int i;
    for(i = 0; i < MAX_FORTUNE; i++) {
        if(fortunes[i].length == 0) {
            strncpy(fortunes[i].text, text, MAX_LENGTH);
            fortunes[i].length = strlen(text);
            return;
        }
    }
}

void print_fortune(fortune fortune) {
    printf("%s\n", fortune.text);
}

int main(int argc, char** argv) {
    srand(time(NULL));
    fortune fortunes[MAX_FORTUNE];
    init_fortunes(fortunes);

    add_fortune(fortunes, "You will meet a tall, dark stranger.");
    add_fortune(fortunes, "A financial opportunity is coming your way.");
    add_fortune(fortunes, "Beware of the Ides of March.");

    int choice;
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Please choose a fortune:\n");
    printf("1. Love and Relationships\n");
    printf("2. Wealth and Prosperity\n");
    printf("3. Health and Well-being\n");
    printf("4. Random Fortune\n");

    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Your love life will be full of surprises.\n");
            break;
        case 2:
            printf("You will come into a large sum of money.\n");
            break;
        case 3:
            printf("You will enjoy good health for years to come.\n");
            break;
        case 4:
            int index = rand() % MAX_FORTUNE;
            print_fortune(fortunes[index]);
            break;
        default:
            printf("Invalid choice.\n");
    }

    return 0;
}