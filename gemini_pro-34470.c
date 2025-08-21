//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define MESSAGE "My dearest Juliet, I love thee more than words can say!"

int main(void) {
  int p1[2], p2[2];

  if (pipe(p1) == -1 || pipe(p2) == -1) {
    perror("pipe");
    exit(EXIT_FAILURE);
  }

  switch (fork()) {
    case -1:
      perror("fork");
      exit(EXIT_FAILURE);

    case 0:  // Romeo
      close(p1[1]);
      close(p2[0]);

      char buffer[1024];
      while (read(p1[0], buffer, sizeof(buffer)) > 0) {
        printf("Romeo: \"%s\"\n", buffer);
        write(p2[1], MESSAGE, strlen(MESSAGE) + 1);
      }

      close(p1[0]);
      close(p2[1]);
      exit(EXIT_SUCCESS);

    default:  // Juliet
      close(p1[0]);
      close(p2[1]);

      write(p1[1], "O Romeo, Romeo! Wherefore art thou Romeo?", 45);
      while (read(p2[0], buffer, sizeof(buffer)) > 0) {
        printf("Juliet: \"%s\"\n", buffer);
        write(p1[1], "My love for thee is as deep as the ocean!", 38);
      }

      close(p1[1]);
      close(p2[0]);
      wait(NULL);
      exit(EXIT_SUCCESS);
  }

  return EXIT_SUCCESS;
}