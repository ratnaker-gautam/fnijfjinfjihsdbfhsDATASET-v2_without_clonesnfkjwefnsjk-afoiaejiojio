//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAXWORD 1024

struct node {
  char *word;
  struct node *next;
};

struct node *head = NULL;

void
addword(char *word)
{
  struct node *new;

  new = malloc(sizeof(struct node));
  if (new == NULL) {
    perror("malloc");
    exit(1);
  }
  new->word = strdup(word);
  if (new->word == NULL) {
    perror("strdup");
    exit(1);
  }
  new->next = head;
  head = new;
}

int
findword(char *word)
{
  struct node *p;

  for (p = head; p != NULL; p = p->next) {
    if (strcmp(p->word, word) == 0) {
      return 1;
    }
  }
  return 0;
}

int
main(int argc, char *argv[])
{
  int fd;
  char buf[MAXWORD];
  int i;

  if (argc != 2) {
    fprintf(stderr, "usage: %s dictionary\n", argv[0]);
    exit(1);
  }

  fd = open(argv[1], O_RDONLY);
  if (fd == -1) {
    perror("open");
    exit(1);
  }

  while (read(fd, buf, MAXWORD) > 0) {
    for (i = 0; i < strlen(buf); i++) {
      if (buf[i] == '\n') {
        buf[i] = '\0';
      }
    }
    addword(buf);
  }

  close(fd);

  while (fgets(buf, MAXWORD, stdin) != NULL) {
    for (i = 0; i < strlen(buf); i++) {
      if (buf[i] == '\n') {
        buf[i] = '\0';
      }
    }
    if (!findword(buf)) {
      printf("%s\n", buf);
    }
  }

  return 0;
}