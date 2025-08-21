//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 100

typedef struct {
    char text[80];
    int length;
} fortune;

void init_fortunes(fortune fortunes[]) {
    int i;
    for (i = 0; i < MAX_FORTUNES; i++) {
        fortunes[i].length = 0;
    }
}

void add_fortune(fortune fortunes[], char* text) {
    int i, j;
    for (i = 0; i < MAX_FORTUNES; i++) {
        if (fortunes[i].length == 0) {
            strncpy(fortunes[i].text, text, 79);
            fortunes[i].length = strlen(text);
            return;
        }
    }
}

void print_fortune(fortune fortune) {
    printf("Your fortune: %s\n", fortune.text);
}

int main() {
    srand(time(NULL));
    fortune fortunes[MAX_FORTUNES];
    init_fortunes(fortunes);

    add_fortune(fortunes, "You will meet a tall, dark stranger.");
    add_fortune(fortunes, "A financial windfall is in your future.");
    add_fortune(fortunes, "Beware of a friend who is not what they seem.");
    add_fortune(fortunes, "Your hard work will soon pay off.");
    add_fortune(fortunes, "A new opportunity will present itself to you.");

    int choice;
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Please choose a number between 1 and %d:\n", MAX_FORTUNES);
    scanf("%d", &choice);

    print_fortune(fortunes[choice - 1]);

    return 0;
}