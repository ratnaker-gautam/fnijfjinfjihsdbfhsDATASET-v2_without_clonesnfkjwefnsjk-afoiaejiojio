//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 256
#define HIST_SIZE 10

char cmd_history[HIST_SIZE][MAX_CMD_LEN];
int hist_pos = 0;

void add_cmd_history(char *cmd)
{
  if (hist_pos >= HIST_SIZE)
  {
    hist_pos = 0;
  }

  strcpy(cmd_history[hist_pos], cmd);
  hist_pos++;
}

char *get_cmd_history(int idx)
{
  return cmd_history[idx];
}

int main()
{
  char cmd[MAX_CMD_LEN];

  printf("Welcome to the Lovelace Shell!\n");

  while (1)
  {
    printf("$ ");
    fgets(cmd, MAX_CMD_LEN, stdin);

    add_cmd_history(cmd);

    // Process the command
    switch (cmd[0])
    {
      case 'h':
        printf("History:\n");
        for (int i = 0; i < hist_pos; i++)
        {
          printf("%d. %s\n", i + 1, get_cmd_history(i));
        }
        break;

      case 'q':
        exit(0);
        break;

      default:
        printf("Unknown command.\n");
    }
  }

  return 0;
}