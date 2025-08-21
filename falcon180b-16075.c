//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
} fortune_t;

void init_fortunes(fortune_t fortunes[MAX_FORTUNES]) {
    int i;

    for(i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i].text[0] = '\0';
    }
}

void add_fortune(fortune_t fortunes[MAX_FORTUNES], const char* new_fortune) {
    int i, j;

    for(i = 0; i < MAX_FORTUNES; i++) {
        if(fortunes[i].text[0] == '\0') {
            strncpy(fortunes[i].text, new_fortune, MAX_FORTUNE_LENGTH - 1);
            fortunes[i].text[MAX_FORTUNE_LENGTH - 1] = '\0';
            return;
        }
    }
}

void print_fortune(const fortune_t* fortune) {
    printf("%s\n", fortune->text);
}

int main() {
    srand(time(NULL));

    fortune_t fortunes[MAX_FORTUNES];
    init_fortunes(fortunes);

    add_fortune(fortunes, "You will meet a tall, dark stranger.");
    add_fortune(fortunes, "A financial windfall is in your future.");
    add_fortune(fortunes, "Beware of the Ides of March.");

    int choice;

    do {
        printf("Enter your choice:\n");
        printf("1. Get a fortune\n");
        printf("2. Add a fortune\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Your fortune is:\n");
                int index = rand() % MAX_FORTUNES;
                print_fortune(&fortunes[index]);
                break;
            case 2:
                char new_fortune[MAX_FORTUNE_LENGTH];
                printf("Enter your new fortune:\n");
                scanf("%s", new_fortune);
                add_fortune(fortunes, new_fortune);
                printf("Fortune added.\n");
                break;
            case 3:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while(choice!= 3);

    return 0;
}