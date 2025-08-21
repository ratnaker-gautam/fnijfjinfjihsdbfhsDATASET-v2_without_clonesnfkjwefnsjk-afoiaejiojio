//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 10

void play_game();

int main()
{
  play_game();
  return 0;
}

void play_game()
{
  int num_guesses = 0;
  int secret_num = rand() % MAX_NUM + 1;
  char guess_char;

  printf("Welcome to the Great Detective Game. You are Sherlock Holmes.\n");
  printf("Please guess a number between 1 and 10.\n");

  do
  {
    guess_char = getchar();
    num_guesses++;

    if (guess_char == 'q')
    {
      printf("Thank you for playing. You have quit the game.\n");
      break;
    }

    if (guess_char == secret_num)
    {
      printf("Congratulations, you have solved the case!\n");
      break;
    }

    if (guess_char < secret_num)
    {
      printf("Your guess is too low. Please try again.\n");
    }

    if (guess_char > secret_num)
    {
      printf("Your guess is too high. Please try again.\n");
    }

  } while (num_guesses < MAX_NUM);

  if (num_guesses == MAX_NUM)
  {
    printf("Sorry, you have run out of guesses. The answer was %d.\n", secret_num);
  }
}