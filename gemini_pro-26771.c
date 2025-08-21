//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

void parse_command(char *line, char **argv) {
  while (*line != '\0') {  
    while (*line == ' ') { 
      *line++ = '\0';  
    }  
    *argv++ = line;  
    while (*line != '\0' && *line != ' ') { 
      line++;  
    }  
  }  
  *argv = '\0';  
}

void execute_command(char **argv) {
  pid_t pid = fork();
  if (pid == -1) {
    perror("fork");
    exit(1);
  } else if (pid == 0) {
    if (execvp(argv[0], argv) == -1) {
      perror("execvp");
      exit(1);
    }
  } else {
    int status;
    waitpid(pid, &status, 0);
  }
}

int main(int argc, char *argv[]) {
  char line[1024];
  char *args[10];

  while (1) {
    printf("Thy Bidding, Good Ser? ");
    fgets(line, 1024, stdin);

    if (strcmp(line, "exit\n") == 0) {
      break;
    }

    parse_command(line, args);
    execute_command(args);
  }

  return 0;
}