//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void play_haunted_house(void)
{
  // Create a spooky atmosphere
  srand(time(NULL));
  int r = rand() % 3;
  switch (r)
  {
    case 0:
      printf("A cold wind whispers secrets through the decaying walls.\n");
      break;
    case 1:
      printf("The scent of decaying roses and burning candles fills the air.\n");
      break;
    case 2:
      printf("A chilling symphony of echoes and moans reverberates through the halls.\n");
      break;
  }

  // Introduce the haunted house
  printf("You find yourself in a dilapidated haunted house. The only sound is your own breathing and the clock ticking.\n");

  // Create a series of spooky events
  int i = 0;
  for (i = 0; i < 5; i++)
  {
    r = rand() % 3;
    switch (r)
    {
      case 0:
        printf("Suddenly, a gust of wind slams the front door shut.\n");
        break;
      case 1:
        printf("A cold hand brushes against your arm.\n");
        break;
      case 2:
        printf("A disembodied voice whispers your name in your ear.\n");
        break;
    }
  }

  // Conclude the haunted house
  printf("You escape the haunted house, but the feeling of dread lingers.\n");
}

int main()
{
  play_haunted_house();
  return 0;
}