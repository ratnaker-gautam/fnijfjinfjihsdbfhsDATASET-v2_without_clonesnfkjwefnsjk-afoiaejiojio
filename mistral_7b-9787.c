//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define QUESTIONS_LENGTH 100

const char *questions[MAX_QUESTIONS] = {
    "What color is the future wearing?\n",
    "Which way does the wind of fortune blow?\n",
    "What shape is your destiny taking?\n",
    "What hue is the path of success painted?\n",
    "Which number is your fortune's favorite?\n",
    "What creature guards the door of opportunity?\n",
    "What sign does the cosmos have for you today?\n",
    "What hidden treasure awaits you in the future?\n",
    "What message does the universe whisper to you?\n",
    "What is the secret name of your future?\n"
};

const char *answers[MAX_QUESTIONS] = {
    "Blue as the deepest ocean.\n",
    "North, towards new beginnings.\n",
    "A circle, with no end and no start.\n",
    "Red as the rising sun.\n",
    "Seven, the number of completion.\n",
    "A dragon, guarding the treasure.\n",
    "The stars align in the sign of Libra.\n",
    "A golden key, unlocking the door to fortune.\n",
    "A secret message, only you can decipher.\n",
    "Your future name is 'The Seeker'.\n"
};

int main(void) {
    srand(time(NULL));
    int questions_asked = 0;

    printf("Welcome to the Automated Fortune Teller! I will ask you 10 questions,\n");
    printf("each with a magical answer that will reveal a glimpse of your future.\n");

    while (questions_asked < MAX_QUESTIONS) {
        int random_question = rand() % MAX_QUESTIONS;
        printf("%s", questions[random_question]);
        printf("%s", answers[random_question]);
        printf("\n");
        questions_asked++;
    }

    printf("Your fortune telling session is now complete. May your future be filled with wonder and success!\n");

    return EXIT_SUCCESS;
}