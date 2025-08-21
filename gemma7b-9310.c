//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void HauntedHouse(int);

int main()
{
  HauntedHouse(1);
  return 0;
}

void HauntedHouse(int num)
{
  if (num == 1)
  {
    system("clear");
    printf("You have entered the Haunted House!\n");
    printf("The wind howls through the trees...\n");
    printf("You hear footsteps approaching...\n");
  }
  else if (num == 2)
  {
    system("clear");
    printf("The door swings open...\n");
    printf("A cold wind blows through your hair...\n");
    printf("You see a ghostly figure standing in the hallway...\n");
  }
  else if (num == 3)
  {
    system("clear");
    printf("The ghostly figure turns to you...\n");
    printf("Its eyes glow with an unnatural light...\n");
    printf("It whispers secrets in your ear...\n");
  }
  else if (num == 4)
  {
    system("clear");
    printf("The ghostly figure reaches out to you...\n");
    printf("Do you want to fight back? (Y/N) ");
    char answer;
    scanf("%c", &answer);

    if (answer == 'Y')
    {
      system("clear");
      printf("You fight back against the ghostly figure...\n");
      printf("The ghostly figure retreats...\n");
    }
    else if (answer == 'N')
    {
      system("clear");
      printf("You freeze in terror...\n");
      printf("The ghostly figure takes your soul...\n");
    }
  }
}