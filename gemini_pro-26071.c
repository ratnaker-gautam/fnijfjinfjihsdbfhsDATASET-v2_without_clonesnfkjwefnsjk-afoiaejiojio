//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct diary_entry {
  char *date;
  char *content;
};

struct diary {
  int num_entries;
  struct diary_entry *entries;
};

int main() {
  struct diary diary;
  diary.num_entries = 0;
  diary.entries = NULL;

  while (1) {
    int choice;
    printf("What do you want to do?\n");
    printf("1. Add an entry\n");
    printf("2. View an entry\n");
    printf("3. Delete an entry\n");
    printf("4. Quit\n");
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        add_entry(&diary);
        break;
      case 2:
        view_entry(&diary);
        break;
      case 3:
        delete_entry(&diary);
        break;
      case 4:
        quit(&diary);
        break;
      default:
        printf("Invalid choice\n");
    }
  }

  return 0;
}

void add_entry(struct diary *diary) {
  char *date = (char *)malloc(11);
  char *content = (char *)malloc(256);

  printf("Enter the date (YYYY-MM-DD): ");
  scanf("%s", date);

  printf("Enter the content: ");
  scanf(" %[^\n]s", content);  // Read the rest of the line

  struct diary_entry *new_entry = (struct diary_entry *)malloc(sizeof(struct diary_entry));
  new_entry->date = date;
  new_entry->content = content;

  diary->entries = realloc(diary->entries, (diary->num_entries + 1) * sizeof(struct diary_entry));
  diary->entries[diary->num_entries] = *new_entry;
  diary->num_entries++;

  printf("Entry added!\n");
}

void view_entry(struct diary *diary) {
  int entry_num;
  printf("Enter the entry number: ");
  scanf("%d", &entry_num);

  if (entry_num < 0 || entry_num >= diary->num_entries) {
    printf("Invalid entry number\n");
    return;
  }

  struct diary_entry *entry = &diary->entries[entry_num];
  printf("Date: %s\n", entry->date);
  printf("Content: %s\n", entry->content);
}

void delete_entry(struct diary *diary) {
  int entry_num;
  printf("Enter the entry number: ");
  scanf("%d", &entry_num);

  if (entry_num < 0 || entry_num >= diary->num_entries) {
    printf("Invalid entry number\n");
    return;
  }

  for (int i = entry_num; i < diary->num_entries - 1; i++) {
    diary->entries[i] = diary->entries[i + 1];
  }

  diary->num_entries--;
  diary->entries = realloc(diary->entries, diary->num_entries * sizeof(struct diary_entry));

  printf("Entry deleted!\n");
}

void quit(struct diary *diary) {
  for (int i = 0; i < diary->num_entries; i++) {
    free(diary->entries[i].date);
    free(diary->entries[i].content);
  }

  free(diary->entries);

  printf("Goodbye!\n");
  exit(0);
}