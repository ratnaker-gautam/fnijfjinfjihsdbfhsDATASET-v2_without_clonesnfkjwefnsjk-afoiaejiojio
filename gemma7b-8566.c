//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

void surreal_fitness_tracker(int hr, int min, int sec)
{
  int random_num = rand() % 10;
  char zodiac_sign = 'A' + random_num;

  printf("The cosmic clock strikes: %02d:%02d:%02d\n", hr, min, sec);
  printf("Your astrological sign is: %c\n", zodiac_sign);
  printf("Your heart rate is: %d BPM\n", hr);
  printf("Your respiration rate is: %d BPM\n", min);
  printf("Your sweat production is: %d%%\n", sec);

  switch (random_num)
  {
    case 0:
      printf("You are in a serene forest, listening to birdsong.\n");
      break;
    case 1:
      printf("You are dancing with the wind, feeling carefree.\n");
      break;
    case 2:
      printf("You are exploring the underwater world, swimming with dolphins.\n");
      break;
    case 3:
      printf("You are climbing a mountain, reaching new heights.\n");
      break;
    case 4:
      printf("You are flying through the stars, experiencing cosmic wonder.\n");
      break;
    case 5:
      printf("You are immersed in a dreamworld, filled with whimsical creatures.\n");
      break;
    case 6:
      printf("You are in the midst of a musical performance, captivated by the rhythm.\n");
      break;
    case 7:
      printf("You are exploring the galaxy, discovering new planets.\n");
      break;
    case 8:
      printf("You are meditating, finding inner peace.\n");
      break;
    case 9:
      printf("You are connecting with the earth, feeling grounded.\n");
      break;
  }
}

int main()
{
  surreal_fitness_tracker(8, 15, 23);

  return 0;
}