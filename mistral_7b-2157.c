//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define QUESTIONS_PER_ROUND 3

const char *questions[MAX_QUESTIONS] = {
  "What's the name of your secret crush?",
  "What's your favorite color?",
  "What's your zodiac sign?",
  "What's the most precious thing you own?",
  "If you could be any animal, which one would you be?",
  "What's the one thing you wish you could do but can't?",
  "What's the one food you can't resist?",
  "What's the one place you've always wanted to visit?",
  "What's your biggest fear?",
  "If you could have any superpower, what would it be?"
};

const char *answers[MAX_QUESTIONS] = {
  "I sense a love blossoming for someone named Alex.",
  "Your favorite color is the color of the rainbow.",
  "Your zodiac sign is Scorpio. You're a mysterious one.",
  "Your most precious thing is a locket with a picture of your family.",
  "If you could be any animal, you'd be an eagle, soaring high.",
  "You wish you could play the piano, but you never learned.",
  "Your favorite food is chocolate.",
  "The one place you've always wanted to visit is Paris.",
  "Your biggest fear is spiders.",
  "If you could have any superpower, you'd choose to fly."
};

void askQuestion(int questionIndex) {
  printf("Question %d: %s\n", questionIndex + 1, questions[questionIndex]);
}

void tellFortune(int questionIndex) {
  printf("Answer: %s\n", answers[questionIndex]);
}

int main() {
  srand(time(NULL));

  int round = 0;
  int questionsAsked = 0;
  int randomQuestionIndex = 0;

  while (questionsAsked < MAX_QUESTIONS) {
    round++;

    if (round > 1) {
      printf("\nRound %d:\n", round);
    }

    askQuestion(randomQuestionIndex % MAX_QUESTIONS);

    randomQuestionIndex = rand() % MAX_QUESTIONS;

    tellFortune(randomQuestionIndex);

    questionsAsked++;
  }

  printf("\nYour fortune has been told!\n");

  return 0;
}