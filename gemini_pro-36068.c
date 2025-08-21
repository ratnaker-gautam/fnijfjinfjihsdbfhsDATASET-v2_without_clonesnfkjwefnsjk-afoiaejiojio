//GEMINI-pro DATASET v1.0 Category: System administration ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
  // Cheerful greetings!
  printf("Hello there, fellow System Administrator!\n");
  printf("Let's embark on a whimsical adventure in the realm of C programming!\n");

  // Get the current time, we're going to be punctual!
  time_t now = time(NULL);
  struct tm *tm = localtime(&now);
  char time_buf[26];
  strftime(time_buf, sizeof(time_buf), "%a, %b %d, %Y %H:%M:%S %Z", tm);

  // Let's display the current time in a fun and fancy way!
  printf("Look at the time, it's %s!\n", time_buf);

  // Now, let's create a child process, just for kicks!
  pid_t child_pid = fork();
  if (child_pid < 0) {
    // Oh dear, something went wrong!
    perror("Fork failed!");
    exit(EXIT_FAILURE);
  } else if (child_pid == 0) {
    // We're in the child process!
    printf("Hey there, I'm the child process with PID %d.\n", getpid());
    printf("My parent's PID is %d.\n", getppid());
    printf("Time to take a nap for 5 seconds...\n");
    sleep(5);
    printf("I'm awake! Goodbye from the child process.\n");
    exit(EXIT_SUCCESS);
  } else {
    // We're back in the parent process!
    printf("Hurray! I'm the parent process with PID %d.\n", getpid());
    printf("My child's PID is %d.\n", child_pid);
    printf("Waiting for my child to finish its adventure...\n");
    int status;
    wait(&status);
    printf("My child has completed its journey. Status: %d\n", status);
  }

  // Wrapping up!
  printf("Well then, that was a delightful little adventure! Until next time, farewell!\n");

  return EXIT_SUCCESS;
}