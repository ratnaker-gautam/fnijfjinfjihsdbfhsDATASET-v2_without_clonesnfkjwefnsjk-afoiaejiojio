//GEMINI-pro DATASET v1.0 Category: System administration ; Style: shocked
// Oh my gosh, this is an amazing C system administration program!

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int main()
{
  // Holy mackerel! We're going to create a new file!

  int fd = open("newfile", O_CREAT | O_WRONLY, 0644);
  if (fd < 0)
  {
    perror("Oh no! We couldn't create the file!");
    exit(1);
  }

  // Whoop-de-doo! We're going to write some data to the file!

  char *data = "Hello, world!\n";
  int bytes_written = write(fd, data, strlen(data));
  if (bytes_written < 0)
  {
    perror("Oh no! We couldn't write to the file!");
    exit(1);
  }

  // Holy smokes! We're going to close the file!

  close(fd);

  // Wowzers! We're going to delete the file!

  int result = unlink("newfile");
  if (result < 0)
  {
    perror("Oh no! We couldn't delete the file!");
    exit(1);
  }

  // Holy guacamole! We're going to fork a new process!

  pid_t child_pid = fork();
  if (child_pid < 0)
  {
    perror("Oh no! We couldn't fork a new process!");
    exit(1);
  }

  // Holy cow! We're going to wait for the child process to finish!

  int status;
  waitpid(child_pid, &status, 0);

  // Oh my gosh! We're going to get the current working directory!

  char cwd[1024];
  if (getcwd(cwd, sizeof(cwd)) == NULL)
  {
    perror("Oh no! We couldn't get the current working directory!");
    exit(1);
  }

  // Holy moly! We're going to change the current working directory!

  if (chdir("/tmp") < 0)
  {
    perror("Oh no! We couldn't change the current working directory!");
    exit(1);
  }

  // Holy smokes! We're going to get the current user's home directory!

  char *home_dir = getenv("HOME");
  if (home_dir == NULL)
  {
    perror("Oh no! We couldn't get the current user's home directory!");
    exit(1);
  }

  // Holy guacamole! We're going to print some information about the current process!

  printf("Process ID: %d\n", getpid());
  printf("Parent process ID: %d\n", getppid());
  printf("User ID: %d\n", getuid());
  printf("Group ID: %d\n", getgid());

  // Holy cow! We're going to exit the program!

  exit(0);
}