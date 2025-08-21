//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LEN 1024

struct diary_entry {
  time_t timestamp;
  char entry[MAX_ENTRY_LEN];
};

struct digital_diary {
  struct diary_entry entries[MAX_ENTRIES];
  int num_entries;
};

// Create a new digital diary
struct digital_diary* create_diary() {
  struct digital_diary* diary = malloc(sizeof(struct digital_diary));
  if (diary == NULL) {
    return NULL;
  }
  diary->num_entries = 0;
  return diary;
}

// Add a new entry to the diary
int add_entry(struct digital_diary* diary, char* entry) {
  if (diary->num_entries >= MAX_ENTRIES) {
    return -1;
  }
  diary->entries[diary->num_entries].timestamp = time(NULL);
  strcpy(diary->entries[diary->num_entries].entry, entry);
  diary->num_entries++;
  return 0;
}

// Print all entries in the diary
void print_diary(struct digital_diary* diary) {
  for (int i = 0; i < diary->num_entries; i++) {
    printf("%s: %s\n", ctime(&diary->entries[i].timestamp), diary->entries[i].entry);
  }
}

// Free the memory allocated for the diary
void free_diary(struct digital_diary* diary) {
  free(diary);
}

// Main function
int main() {
  // Create a new diary
  struct digital_diary* diary = create_diary();
  if (diary == NULL) {
    return EXIT_FAILURE;
  }

  // Add some entries to the diary
  add_entry(diary, "Dear Diary,\nI had a really great day today! I went to the park and played with my friends.\nI also got a new bike, and I'm so excited to ride it.\n");
  add_entry(diary, "Dear Diary,\nToday was a bit of a bummer. I lost my favorite toy, and I'm really sad.\nI hope I can find it soon.\n");
  add_entry(diary, "Dear Diary,\nI'm feeling really happy today! I got a new puppy, and she's so cute.\nI'm going to name her Luna.\n");

  // Print the diary
  print_diary(diary);

  // Free the memory allocated for the diary
  free_diary(diary);

  return EXIT_SUCCESS;
}