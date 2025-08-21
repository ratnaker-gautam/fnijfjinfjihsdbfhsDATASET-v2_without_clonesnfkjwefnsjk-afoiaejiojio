//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_SIZE 1024

typedef struct {
  char date[11];
  char time[9];
  char entry[MAX_ENTRY_SIZE];
} diary_entry_t;

int main() {
  // Initialize the diary entries
  diary_entry_t entries[MAX_ENTRIES];
  int num_entries = 0;

  // Get the current date and time
  time_t t = time(NULL);
  struct tm *tm = localtime(&t);
  strftime(entries[num_entries].date, sizeof(entries[num_entries].date), "%Y-%m-%d", tm);
  strftime(entries[num_entries].time, sizeof(entries[num_entries].time), "%H:%M:%S", tm);

  // Prompt the user for an entry
  printf("Enter your diary entry:\n");
  fgets(entries[num_entries].entry, sizeof(entries[num_entries].entry), stdin);

  // Remove the newline character from the entry
  char *newline = strchr(entries[num_entries].entry, '\n');
  if (newline != NULL) {
    *newline = '\0';
  }

  // Increment the number of entries
  num_entries++;

  // Save the diary entries to a file
  FILE *fp = fopen("diary.txt", "w");
  if (fp != NULL) {
    for (int i = 0; i < num_entries; i++) {
      fprintf(fp, "%s %s\n%s\n\n", entries[i].date, entries[i].time, entries[i].entry);
    }
    fclose(fp);
  }

  // Print a confirmation message
  printf("Your diary entry has been saved.\n");

  return 0;
}