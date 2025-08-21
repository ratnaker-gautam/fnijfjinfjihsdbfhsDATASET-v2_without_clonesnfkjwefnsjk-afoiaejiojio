//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFSIZE 1024

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    exit(1);
  }

  // open the file
  int fd = open(argv[1], O_RDONLY);
  if (fd == -1) {
    perror("open");
    exit(1);
  }

  // read the file into a buffer
  char buf[BUFSIZE];
  int len = read(fd, buf, BUFSIZE);
  if (len == -1) {
    perror("read");
    exit(1);
  }

  // close the file
  close(fd);

  // check for common spam words
  char *spam_words[] = {"free", "instant", "get", "now", "click", "here", "win", "100%", "you're"};
  int num_spam_words = sizeof(spam_words) / sizeof(char *);
  int found_spam = 0;

  for (int i = 0; i < num_spam_words; i++) {
    if (strstr(buf, spam_words[i]) != NULL) {
      found_spam = 1;
      break;
    }
  }

  // print the result
  if (found_spam) {
    printf("This message is likely spam.\n");
  } else {
    printf("This message is likely not spam.\n");
  }

  return 0;
}