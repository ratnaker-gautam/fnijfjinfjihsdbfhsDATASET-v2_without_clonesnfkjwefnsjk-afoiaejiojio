//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_LIST_SIZE 1024
#define MAX_NAME_SIZE 128

typedef struct {
  char name[MAX_NAME_SIZE];
  char email[MAX_NAME_SIZE];
} mailing_list_entry;

typedef struct {
  mailing_list_entry entries[MAX_LIST_SIZE];
  int size;
} mailing_list;

mailing_list list;

void add_entry(char *name, char *email) {
  if (list.size >= MAX_LIST_SIZE) {
    fprintf(stderr, "Error: Mailing list is full.\n");
    return;
  }

  strcpy(list.entries[list.size].name, name);
  strcpy(list.entries[list.size].email, email);
  list.size++;
}

void remove_entry(char *name) {
  int i;

  for (i = 0; i < list.size; i++) {
    if (strcmp(list.entries[i].name, name) == 0) {
      break;
    }
  }

  if (i == list.size) {
    fprintf(stderr, "Error: Entry not found.\n");
    return;
  }

  for (; i < list.size - 1; i++) {
    list.entries[i] = list.entries[i + 1];
  }

  list.size--;
}

void print_list() {
  int i;

  for (i = 0; i < list.size; i++) {
    printf("%s <%s>\n", list.entries[i].name, list.entries[i].email);
  }
}

int main(int argc, char *argv[]) {
  char *name, *email;

  if (argc < 3) {
    fprintf(stderr, "Usage: %s <name> <email>\n", argv[0]);
    return EXIT_FAILURE;
  }

  name = argv[1];
  email = argv[2];

  add_entry(name, email);

  print_list();

  return EXIT_SUCCESS;
}