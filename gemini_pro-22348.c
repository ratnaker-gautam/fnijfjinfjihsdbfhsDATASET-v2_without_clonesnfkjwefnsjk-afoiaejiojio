//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum length of a diary entry
#define MAX_ENTRY_LENGTH 1024

// Define the structure of a diary entry
typedef struct DiaryEntry {
  time_t timestamp;
  char *entry;
} DiaryEntry;

// Create a new diary entry
DiaryEntry *create_entry(const char *entry_text) {
  DiaryEntry *entry = malloc(sizeof(DiaryEntry));
  if (entry == NULL) {
    fprintf(stderr, "Error: Could not allocate memory for diary entry.\n");
    exit(1);
  }

  entry->timestamp = time(NULL);
  entry->entry = strdup(entry_text);
  if (entry->entry == NULL) {
    fprintf(stderr, "Error: Could not allocate memory for diary entry text.\n");
    exit(1);
  }

  return entry;
}

// Free the memory allocated for a diary entry
void free_entry(DiaryEntry *entry) {
  free(entry->entry);
  free(entry);
}

// Print a diary entry
void print_entry(const DiaryEntry *entry) {
  printf("Timestamp: %s\n", ctime(&entry->timestamp));
  printf("Entry: %s\n", entry->entry);
}

// Load diary entries from a file
DiaryEntry **load_entries(const char *filename, int *num_entries) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    fprintf(stderr, "Error: Could not open diary file %s for reading.\n", filename);
    exit(1);
  }

  // Count the number of lines in the file
  int num_lines = 0;
  char line[MAX_ENTRY_LENGTH];
  while (fgets(line, MAX_ENTRY_LENGTH, file) != NULL) {
    num_lines++;
  }

  // Allocate memory for the diary entries
  DiaryEntry **entries = malloc(num_lines * sizeof(DiaryEntry *));
  if (entries == NULL) {
    fprintf(stderr, "Error: Could not allocate memory for diary entries.\n");
    exit(1);
  }

  // Rewind the file pointer to the beginning of the file
  rewind(file);

  // Load the diary entries from the file
  int i = 0;
  while (fgets(line, MAX_ENTRY_LENGTH, file) != NULL) {
    // Remove the newline character from the end of the line
    line[strlen(line) - 1] = '\0';

    // Create a new diary entry
    DiaryEntry *entry = create_entry(line);

    // Add the entry to the array of entries
    entries[i] = entry;

    i++;
  }

  // Close the file
  fclose(file);

  // Set the number of entries
  *num_entries = num_lines;

  // Return the array of entries
  return entries;
}

// Save diary entries to a file
void save_entries(const DiaryEntry **entries, int num_entries, const char *filename) {
  FILE *file = fopen(filename, "w");
  if (file == NULL) {
    fprintf(stderr, "Error: Could not open diary file %s for writing.\n", filename);
    exit(1);
  }

  // Save the diary entries to the file
  for (int i = 0; i < num_entries; i++) {
    fprintf(file, "%s\n", entries[i]->entry);
  }

  // Close the file
  fclose(file);
}

// Get the current date and time as a string
char *get_current_date_and_time() {
  time_t now = time(NULL);
  struct tm *tm_info = localtime(&now);

  char *date_and_time = malloc(100);
  if (date_and_time == NULL) {
    fprintf(stderr, "Error: Could not allocate memory for date and time string.\n");
    exit(1);
  }

  strftime(date_and_time, 100, "%Y-%m-%d %H:%M:%S", tm_info);

  return date_and_time;
}

// Get the user's input as a string
char *get_user_input(const char *prompt) {
  printf("%s", prompt);

  char *input = NULL;
  size_t len = 0;
  getline(&input, &len, stdin);

  // Remove the newline character from the end of the input
  input[strlen(input) - 1] = '\0';

  return input;
}

// Main function
int main() {
  // Load the diary entries from the file
  int num_entries;
  DiaryEntry **entries = load_entries("diary.txt", &num_entries);

  // Get the user's input
  char *input = get_user_input("Enter a command (add, list, delete, quit): ");

  // Process the user's input
  while (strcmp(input, "quit") != 0) {
    if (strcmp(input, "add") == 0) {
      // Get the user's input for the diary entry
      char *entry_text = get_user_input("Enter your diary entry: ");

      // Create a new diary entry
      DiaryEntry *entry = create_entry(entry_text);

      // Add the entry to the array of entries
      entries = realloc(entries, (num_entries + 1) * sizeof(DiaryEntry *));
      entries[num_entries] = entry;

      num_entries++;

      // Save the diary entries to the file
      save_entries(entries, num_entries, "diary.txt");

      printf("Diary entry added.\n");
    } else if (strcmp(input, "list") == 0) {
      // Print the diary entries
      for (int i = 0; i < num_entries; i++) {
        print_entry(entries[i]);
        printf("\n");
      }
    } else if (strcmp(input, "delete") == 0) {
      // Get the user's input for the diary entry to delete
      int entry_number = atoi(get_user_input("Enter the number of the diary entry to delete: "));

      // Delete the entry from the array of entries
      free_entry(entries[entry_number - 1]);
      for (int i = entry_number - 1; i < num_entries - 1; i++) {
        entries[i] = entries[i + 1];
      }

      num_entries--;

      // Save the diary entries to the file
      save_entries(entries, num_entries, "diary.txt");

      printf("Diary entry deleted.\n");
    } else {
      printf("Invalid command. Please enter a valid command (add, list, delete, quit): ");
    }

    // Get the user's input
    input = get_user_input("Enter a command (add, list, delete, quit): ");
  }

  // Free the memory allocated for the diary entries
  for (int i = 0; i < num_entries; i++) {
    free_entry(entries[i]);
  }
  free(entries);

  return 0;
}