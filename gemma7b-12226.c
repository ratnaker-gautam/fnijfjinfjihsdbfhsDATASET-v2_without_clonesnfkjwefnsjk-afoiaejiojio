//Gemma-7B DATASET v1.0 Category: Drone Remote Control ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
  char command[20];

  printf("Enter a command: ");
  scanf("%s", command);

  if (strcmp(command, "forward") == 0)
  {
    forward();
  }
  else if (strcmp(command, "back") == 0)
  {
    back();
  }
  else if (strcmp(command, "left") == 0)
  {
    left();
  }
  else if (strcmp(command, "right") == 0)
  {
    right();
  }
  else if (strcmp(command, "stop") == 0)
  {
    stop();
  }
  else
  {
    printf("Invalid command.\n");
  }

  return 0;
}

void forward()
{
  printf("Going forward...\n");
}

void back()
{
  printf("Going back...\n");
}

void left()
{
  printf("Going left...\n");
}

void right()
{
  printf("Going right...\n");
}

void stop()
{
  printf("Stopped.\n");
}