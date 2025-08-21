//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: Alan Turing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

struct Entry {
  char title[100];
  char body[1000];
  time_t timestamp;
};

struct Diary {
  struct Entry entries[MAX_ENTRIES];
  int num_entries;
};

struct Diary diary;

void init_diary() {
  diary.num_entries = 0;
}

void add_entry(char *title, char *body) {
  if (diary.num_entries >= MAX_ENTRIES) {
    printf("Diary is full!\n");
    return;
  }

  strcpy(diary.entries[diary.num_entries].title, title);
  strcpy(diary.entries[diary.num_entries].body, body);
  diary.entries[diary.num_entries].timestamp = time(NULL);
  diary.num_entries++;
}

void list_entries() {
  for (int i = 0; i < diary.num_entries; i++) {
    printf("%s\n", diary.entries[i].title);
  }
}

void view_entry(char *title) {
  for (int i = 0; i < diary.num_entries; i++) {
    if (strcmp(diary.entries[i].title, title) == 0) {
      printf("%s\n", diary.entries[i].body);
      return;
    }
  }

  printf("Entry not found!\n");
}

void edit_entry(char *title, char *new_body) {
  for (int i = 0; i < diary.num_entries; i++) {
    if (strcmp(diary.entries[i].title, title) == 0) {
      strcpy(diary.entries[i].body, new_body);
      return;
    }
  }

  printf("Entry not found!\n");
}

void delete_entry(char *title) {
  for (int i = 0; i < diary.num_entries; i++) {
    if (strcmp(diary.entries[i].title, title) == 0) {
      for (int j = i; j < diary.num_entries - 1; j++) {
        diary.entries[j] = diary.entries[j + 1];
      }
      diary.num_entries--;
      return;
    }
  }

  printf("Entry not found!\n");
}

int main() {
  init_diary();

  add_entry("My first entry", "This is my first entry in my digital diary.");
  add_entry("My second entry", "This is my second entry in my digital diary.");
  add_entry("My third entry", "This is my third entry in my digital diary.");

  list_entries();

  view_entry("My second entry");

  edit_entry("My third entry", "This is my edited third entry.");

  delete_entry("My first entry");

  list_entries();

  return 0;
}