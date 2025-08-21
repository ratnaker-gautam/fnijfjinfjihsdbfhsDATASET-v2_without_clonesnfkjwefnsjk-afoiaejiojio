//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct fortune {
  char *text;
  int length;
};

struct fortune fortunes[] = {
  { "The game is afoot.", 15 },
  { "Elementary, my dear Watson.", 26 },
  { "It's not the size of the dog in the fight, it's the size of the fight in the dog.", 75 },
  { "When you have eliminated the impossible, whatever remains, however improbable, must be the truth.", 77 },
  { "I never make mistakes. My conclusions are infallible.", 46 },
  { "There is nothing more deceptive than an obvious fact.", 45 },
  { "You see, but you do not observe.", 28 },
  { "Data! Data! Data!", 15 },
  { "The world is full of obvious things which nobody by any chance ever observes.", 70 },
  { "It is a capital mistake to theorise before one has data.", 49 },
  { "I should never have suspected him. He seemed to be so respectable.", 59 },
  { "You have been in Afghanistan, I perceive.", 36 },
  { "Life is infinitely stranger than anything the mind of man could invent.", 64 },
  { "You must not lose your powers of observation, Watson.", 45 },
  { "I am the last and highest court of appeal in detection.", 46 },
  { "Knowledge is power. Power is dangerous. Absolute knowledge is absolutely dangerous.", 70 },
  { "It is a mistake to confound strangeness with mystery.", 45 },
  { "Watson, some day you will be wiser than you are now.", 44 },
  { "The world is a great stage, and we are but actors upon it.", 47 },
  { "Life is a series of surprises.", 26 },
  { "The game is on.", 13 },
  { "The best way to learn is by doing.", 31 },
  { "The greatest glory in living lies not in never falling, but in rising every time we fall.", 70 },
  { "The only true wisdom is in knowing you know nothing.", 43 },
  { "The world is but a canvas to our imaginations.", 40 },
  { "Life is a mystery to be lived, not a problem to be solved.", 49 },
  { "The greatest wealth is the wealth of knowledge.", 37 },
  { "The only constant is change.", 25 },
  { "The true measure of a man is not how he is treated by others, but how he treats others.", 71 },
  { "The world is a book, and those who do not travel read only one page.", 59 },
  { "The more you know, the less you understand.", 38 },
  { "The only person you are destined to become is the person you decide to be.", 65 },
  { "The greatest glory in living lies not in never falling, but in rising every time we fall.", 70 },
  { "The future belongs to those who believe in the beauty of their dreams.", 60 },
  { "The best and most beautiful things in the world cannot be seen or even touched - they must be felt with the heart.", 69 },
  { "The greatest wealth is the wealth of knowledge.", 37 },
  { "The only true wisdom is in knowing you know nothing.", 43 },
  { "The world is but a canvas to our imaginations.", 40 },
  { "Life is a mystery to be lived, not a problem to be solved.", 49 },
  { "The only constant is change.", 25 },
  { "The true measure of a man is not how he is treated by others, but how he treats others.", 71 },
  { "The world is a book, and those who do not travel read only one page.", 59 },
  { "The more you know, the less you understand.", 38 },
  { "The only person you are destined to become is the person you decide to be.", 65 },
  { "The greatest glory in living lies not in never falling, but in rising every time we fall.", 70 },
  { "The future belongs to those who believe in the beauty of their dreams.", 60 },
  { "The best and most beautiful things in the world cannot be seen or even touched - they must be felt with the heart.", 69 }
};

int main(void) {
  srand(time(NULL));

  int index = rand() % (sizeof(fortunes) / sizeof(fortunes[0]));

  printf("Your fortune: %s\n", fortunes[index].text);

  return 0;
}