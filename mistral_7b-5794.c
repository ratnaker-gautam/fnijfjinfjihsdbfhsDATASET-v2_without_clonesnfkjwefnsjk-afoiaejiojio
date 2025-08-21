//MISTRAL-7B DATASET v1.0 Category: Game ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_QUOTES 10

typedef struct {
    char quote[100];
    char author[50];
} Quote;

Quote quotes[NUM_QUOTES] = {
    {"Two things are infinite: the universe and human stupidity; and I'm not sure about the universe.", "Albert Einstein"},
    {"I have a dream that my four little children will one day live in a nation where they will not be judged by the color of their skin but by the content of their character.", "Martin Luther King Jr."},
    {"The only way to do great work is to love what you do.", "Steve Jobs"},
    {"Your time is limited, don't waste it living someone else's life.", "Steve Jobs"},
    {"The greatest glory in living is to become a blessing to others.", "William Penn"},
    {"The way to get started is to quit talking and begin doing.", "Walt Disney"},
    {"Believe you can and you're halfway there.", "Theodore Roosevelt"},
    {"The greatest discovery of all time is that a person can change his future by merely changing his attitude.", "Oprah Winfrey"},
    {"You miss 100% of the shots you don't take.", "Wayne Gretzky"},
    {"You are not a drop in the ocean. You are the entire ocean in a drop.", "Rumi"}
};

int main() {
    srand(time(NULL));
    int i, j;
    int guesses = 0;

    Quote randomQuote = quotes[rand() % NUM_QUOTES];

    printf("Welcome to the Genius Quotes Game!\n");
    printf("I have a quote in mind. Your task is to guess the quote and its author.\n");
    printf("Enter your guess for the quote: ");

    while (1) {
        char guessQuote[100];
        fgets(guessQuote, sizeof(guessQuote), stdin);
        guessQuote[strcspn(guessQuote, "\n")] = '\0';

        if (strcmp(guessQuote, randomQuote.quote) == 0) {
            printf("Congratulations! You guessed the quote correctly.\n");
            printf("Now guess the author: ");

            char guessAuthor[50];
            fgets(guessAuthor, sizeof(guessAuthor), stdin);
            guessAuthor[strcspn(guessAuthor, "\n")] = '\0';

            if (strcmp(guessAuthor, randomQuote.author) == 0) {
                printf("Bravo! You guessed both the quote and its author correctly.\n");
                break;
            } else {
                printf("Sorry, that's not the correct author. Try again.\n");
                printf("Enter your guess for the author: ");
            }
        } else {
            printf("Sorry, that's not the correct quote. Try again.\n");
            printf("Enter your guess for the quote: ");
        }

        guesses++;

        if (guesses > 5) {
            printf("Sorry, you ran out of guesses. The correct quote was: '%s' by '%s'.\n", randomQuote.quote, randomQuote.author);
            break;
        }
    }

    return 0;
}