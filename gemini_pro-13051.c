//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1024

typedef struct {
  time_t timestamp;
  char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

DiaryEntry diary[MAX_ENTRIES];
int numEntries = 0;

void addEntry(char *entry) {
  if (numEntries == MAX_ENTRIES) {
    printf("Diary full!\n");
    return;
  }

  diary[numEntries].timestamp = time(NULL);
  strcpy(diary[numEntries].entry, entry);
  numEntries++;
}

void printEntries() {
  for (int i = 0; i < numEntries; i++) {
    printf("%s\n", diary[i].entry);
  }
}

int main() {
  char input[MAX_ENTRY_LENGTH];

  while (1) {
    printf("Enter a diary entry (or q to quit): ");
    fgets(input, MAX_ENTRY_LENGTH, stdin);

    if (strcmp(input, "q\n") == 0) {
      break;
    }

    addEntry(input);
  }

  printf("Your diary entries:\n");
  printEntries();

  return 0;
}