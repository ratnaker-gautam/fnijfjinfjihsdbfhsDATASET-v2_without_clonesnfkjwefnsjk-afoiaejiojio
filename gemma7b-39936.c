//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
  srand(time(NULL));
  int r = rand() % 4;
  switch (r)
  {
    case 0:
      printf("The door creaks open.\n");
      break;
    case 1:
      printf("A cold wind blows through the halls.\n");
      break;
    case 2:
      printf("You hear footsteps in the attic.\n");
      break;
    case 3:
      printf("The smell of burning incense fills the air.\n");
      break;
  }

  r = rand() % 2;
  switch (r)
  {
    case 0:
      printf("A ghostly figure moves slowly towards you.\n");
      break;
    case 1:
      printf("You hear a disembodied voice whispering your name.\n");
      break;
  }

  r = rand() % 3;
  switch (r)
  {
    case 0:
      printf("The hairs on your neck stand on end.\n");
      break;
    case 1:
      printf("You feel cold and helpless.\n");
      break;
    case 2:
      printf("You hear a chilling sound behind you.\n");
      break;
  }

  printf("The hairs on your neck stand on end.\n");

  return 0;
}