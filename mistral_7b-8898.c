//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 10

char *fortunes[NUM_FORTUNES] = {
    "The ancient spirits have spoken: You will find great wealth!",
    "Oh, the wonders of the universe! Your love will be everlasting!",
    "The cosmos aligns in your favor: Success is yours to claim!",
    "A mysterious force whispers: Your enemies will soon crumble!",
    "The stars foretell: You will discover hidden talents!",
    "Prepare to be amazed: Your future is filled with excitement!",
    "An enigmatic force predicts: You will conquer new heights!",
    "The celestial bodies announce: A great opportunity awaits!",
    "The mystic oracle reveals: Your dreams will come true!",
    "An uncanny presence foretells: You will overcome all obstacles!"
};

void print_fortune(int index) {
    printf("\n");
    printf("*****************************************************************************\n");
    printf("*                                                                           *\n");
    printf("*                          YOUR FORTUNE                                     *\n");
    printf("*                                                                           *\n");
    printf("*****************************************************************************\n");
    printf("\n");
    printf("%s\n", fortunes[index]);
}

int main() {
    srand(time(NULL));
    int index = rand() % NUM_FORTUNES;
    print_fortune(index);
    printf("\nWait, what?! That's impossible!\n");
    printf("I don't believe it! This can't be right!\n");
    printf("No way! Are you serious?!?!?!\n");
    printf("Seriously?! This can't be true!\n");
    printf("Come on! I demand a second opinion!\n");
    printf("Fine, let me check again...\n");
    int index2 = rand() % NUM_FORTUNES;
    if (index == index2) {
        printf("Well, I'll be darned! It's the same fortune twice!\n");
        printf("This is unbelievable!\n");
        printf("I need to sit down.\n");
        print_fortune(index2);
    } else {
        printf("Well, that's a relief. Different fortunes.\n");
        print_fortune(index2);
    }
    printf("\nYour fortune reading session has ended.\n");
    printf("Thank you for using our Automated Fortune Teller! Have a great day!\n");
    return 0;
}