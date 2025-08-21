//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: medieval
// Here be a most whimsical and enchanting shell, fit for the fair damsels and noble lords of the realm.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_LINE_LENGTH 100

// A glorious array of commands that the shell understands.
char *commands[] = {
  "lest",      // List the contents of the current directory
  "hither",    // Change the current directory
  "forge",     // Create a new file
  "graven",    // Write to a file
  "read",      // Read from a file
  "alight",    // Run a program
  "depart",    // Exit the shell
  NULL
};

int main(int argc, char **argv) {
  char line[MAX_LINE_LENGTH];
  char *words[MAX_LINE_LENGTH];
  int pid;

  // Greet the user with a right hearty welcome.
  printf("Welcome to the realm of the shell, where thy commands shall be obeyed with haste!\n");

  // While the user does not wish to depart, we shall continue to serve them.
  while (1) {
    // Display the prompt, inviting the user to enter their desires.
    printf("> ");

    // Read the user's input into the line buffer.
    fgets(line, MAX_LINE_LENGTH, stdin);

    // Tokenize the user's input into an array of words.
    int word_count = 0;
    char *word = strtok(line, " ");
    while (word != NULL) {
      words[word_count++] = word;
      word = strtok(NULL, " ");
    }

    // Determine the command that the user has entered.
    int command_index = 0;
    while (commands[command_index] != NULL && strcmp(words[0], commands[command_index]) != 0) {
      command_index++;
    }

    // Execute the appropriate command.
    switch (command_index) {
      case 0:  // lest
        system("ls");
        break;
      case 1:  // hither
        if (chdir(words[1]) != 0) {
          printf("Alas, I could not find the path thou seekest.\n");
        }
        break;
      case 2:  // forge
        FILE *fp = fopen(words[1], "w");
        if (fp == NULL) {
          printf("I could not create the file, my liege.\n");
        } else {
          fclose(fp);
        }
        break;
      case 3:  // graven
        fp = fopen(words[1], "a");
        if (fp == NULL) {
          printf("I could not open the file, my liege.\n");
        } else {
          fprintf(fp, "%s", words[2]);
          fclose(fp);
        }
        break;
      case 4:  // read
        fp = fopen(words[1], "r");
        if (fp == NULL) {
          printf("I could not open the file, my liege.\n");
        } else {
          char buffer[MAX_LINE_LENGTH];
          while (fgets(buffer, MAX_LINE_LENGTH, fp) != NULL) {
            printf("%s", buffer);
          }
          fclose(fp);
        }
        break;
      case 5:  // alight
        pid = fork();
        if (pid == 0) {
          execvp(words[1], words + 1);
          printf("I could not find the program thou seekest.\n");
          exit(1);
        } else {
          waitpid(pid, NULL, 0);
        }
        break;
      case 6:  // depart
        printf("Farewell, fair user! May thy journey be filled with wonder and delight.\n");
        exit(0);
    }
  }

  return 0;
}