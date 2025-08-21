//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_FORTUNES 100
#define MAX_LENGHT 80

typedef struct {
    char text[MAX_LENGHT];
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNES] = {
    {"Thou shalt find great wealth in the land of opportunity."},
    {"A noble steed shall carry thee to victory in battle."},
    {"Thy heart's desire shall be granted by the gods themselves."},
    {"Beware the Ides of March, for they bringeth great peril."},
    {"The stars foretell a journey across vast oceans."},
    {"A fair maiden shall capture thy heart and never let it go."},
    {"Thou shalt ascend to the throne and rule with wisdom and justice."},
    {"The winds of change bloweth thy way, embrace them or be swept away."},
    {"Seek ye the fabled city of gold, but beware its cursed guardians."},
    {"Thy path is fraught with danger, but fear not for thou art brave."}
};

void print_fortune(Fortune fortune) {
    printf("In days of yore, it was foretold:\n%s\n", fortune.text);
}

int main() {
    srand(time(NULL));

    int choice;
    char input[MAX_LENGHT];

    printf("Welcome, noble traveler, to the Automated Fortune Teller!\n");
    printf("I shall divine thy future with the help of the ancient gods.\n");
    printf("Ask me a question or type 'quit' to leave.\n");

    while (1) {
        fgets(input, MAX_LENGHT, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (tolower(input[0]) == 'q') {
            break;
        }

        choice = rand() % MAX_FORTUNES;
        print_fortune(fortunes[choice]);
    }

    return 0;
}