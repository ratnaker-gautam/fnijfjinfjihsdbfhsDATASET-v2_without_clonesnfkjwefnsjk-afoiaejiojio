//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <utime.h>

#define MAX_NAME_LENGTH 256
#define MAX_FILE_LENGTH 4096

// Function to read a file line by line
void readFile(const char *filePath) {
  int fd = open(filePath, O_RDONLY);
  if (fd == -1) {
    perror("Error opening file");
    return;
  }

  char line[MAX_FILE_LENGTH];
  while (read(fd, line, MAX_FILE_LENGTH) > 0) {
    printf("%s\n", line);
  }

  close(fd);
}

// Function to write a file line by line
void writeFile(const char *filePath) {
  int fd = open(filePath, O_WRONLY);
  if (fd == -1) {
    perror("Error opening file");
    return;
  }

  char line[MAX_FILE_LENGTH];
  while (fgets(line, MAX_FILE_LENGTH, stdin) != NULL) {
    write(fd, line, strlen(line));
  }

  close(fd);
}

int main() {
  // Open a file and read it line by line
  readFile("example.txt");

  // Open a file and write to it line by line
  writeFile("new_example.txt");

  // Change the file ownership and permissions
  char owner[] = "new_owner";
  char group[] = "new_group";
  char permissions[] = "rwx";
  chown( "example.txt", owner, group );
  chmod( "example.txt", permissions );

  // Get the file's last modification time and print it
  struct utimbuf ut;
  ut.actime = 123456789;
  ut.modtime = 987654321;
  utime("example.txt", &ut);
  printf("Last modification time: %s\n", ctime(&ut.modtime));

  return 0;
}