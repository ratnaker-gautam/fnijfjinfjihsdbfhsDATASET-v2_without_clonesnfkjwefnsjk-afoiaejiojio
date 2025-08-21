//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 100

typedef struct {
  time_t timestamp;
  char text[MAX_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *text) {
  if (num_entries >= MAX_ENTRIES) {
    printf("Diary is full!\n");
    return;
  }

  entries[num_entries].timestamp = time(NULL);
  strcpy(entries[num_entries].text, text);
  num_entries++;
}

void list_entries() {
  for (int i = 0; i < num_entries; i++) {
    printf("%s\n", ctime(&entries[i].timestamp));
    printf("%s\n\n", entries[i].text);
  }
}

void main() {
  char input[MAX_LENGTH];

  while (1) {
    printf("> ");
    fgets(input, MAX_LENGTH, stdin);

    if (strcmp(input, "add\n") == 0) {
      printf("Enter your entry: ");
      fgets(input, MAX_LENGTH, stdin);
      add_entry(input);
    } else if (strcmp(input, "list\n") == 0) {
      list_entries();
    } else if (strcmp(input, "quit\n") == 0) {
      printf("Goodbye!\n");
      break;
    } else {
      printf("Unknown command!\n");
    }
  }
}