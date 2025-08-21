//Code Llama-13B DATASET v1.0 Category: Digital Diary ; Style: complete
// A C Digital Diary example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 1000

// Structure to store a diary entry
typedef struct {
  char date[11];
  char time[11];
  char message[MAX_LENGTH];
} Entry;

// Function to add a new diary entry
void addEntry(Entry* entries, int* count) {
  if (*count < MAX_ENTRIES) {
    printf("Enter date (DD/MM/YYYY): ");
    scanf("%10s", entries[*count].date);
    printf("Enter time (HH:MM): ");
    scanf("%10s", entries[*count].time);
    printf("Enter message (max %d chars): ", MAX_LENGTH);
    fgets(entries[*count].message, MAX_LENGTH, stdin);
    *count += 1;
  } else {
    printf("Diary is full. Unable to add new entry.\n");
  }
}

// Function to display a diary entry
void displayEntry(Entry entry) {
  printf("Date: %s\n", entry.date);
  printf("Time: %s\n", entry.time);
  printf("Message: %s", entry.message);
}

// Function to display all diary entries
void displayAllEntries(Entry* entries, int count) {
  for (int i = 0; i < count; i++) {
    displayEntry(entries[i]);
    printf("\n");
  }
}

// Main function
int main() {
  Entry entries[MAX_ENTRIES];
  int count = 0;

  while (1) {
    int choice;
    printf("1. Add entry\n2. Display all entries\n3. Exit\n");
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        addEntry(entries, &count);
        break;
      case 2:
        displayAllEntries(entries, count);
        break;
      case 3:
        return 0;
      default:
        printf("Invalid choice.\n");
    }
  }

  return 0;
}