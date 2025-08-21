//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A struct to represent a digital diary entry
typedef struct {
  char date[11];
  char title[51];
  char body[1001];
} DiaryEntry;

// A function to create a new diary entry
DiaryEntry* create_entry(char* date, char* title, char* body) {
  DiaryEntry* entry = malloc(sizeof(DiaryEntry));
  strcpy(entry->date, date);
  strcpy(entry->title, title);
  strcpy(entry->body, body);
  return entry;
}

// A function to print a diary entry
void print_entry(DiaryEntry* entry) {
  printf("Date: %s\n", entry->date);
  printf("Title: %s\n", entry->title);
  printf("Body: %s\n", entry->body);
}

// A function to add a new entry to a digital diary
void add_entry(DiaryEntry** diary, int* diary_size, DiaryEntry* entry) {
  *diary = realloc(*diary, (*diary_size + 1) * sizeof(DiaryEntry));
  (*diary)[*diary_size] = *entry;
  (*diary_size)++;
}

// A function to delete an entry from a digital diary
void delete_entry(DiaryEntry** diary, int* diary_size, int index) {
  for (int i = index; i < *diary_size - 1; i++) {
    (*diary)[i] = (*diary)[i + 1];
  }
  *diary = realloc(*diary, (*diary_size - 1) * sizeof(DiaryEntry));
  (*diary_size)--;
}

// A function to save a digital diary to a file
void save_diary(DiaryEntry* diary, int diary_size, char* filename) {
  FILE* file = fopen(filename, "w");
  for (int i = 0; i < diary_size; i++) {
    fprintf(file, "%s\n", diary[i].date);
    fprintf(file, "%s\n", diary[i].title);
    fprintf(file, "%s\n", diary[i].body);
  }
  fclose(file);
}

// A function to load a digital diary from a file
DiaryEntry* load_diary(char* filename, int* diary_size) {
  FILE* file = fopen(filename, "r");
  DiaryEntry* diary = NULL;
  char line[1024];
  int i = 0;
  while (fgets(line, sizeof(line), file)) {
    if (i == 0) {
      diary = malloc(sizeof(DiaryEntry));
    } else if (i % 3 == 1) {
      strcpy(diary[i / 3].date, line);
    } else if (i % 3 == 2) {
      strcpy(diary[i / 3].title, line);
    } else if (i % 3 == 0) {
      strcpy(diary[i / 3].body, line);
    }
    i++;
  }
  *diary_size = i / 3;
  fclose(file);
  return diary;
}

// A function to print a menu of options for the user
void print_menu() {
  printf("1. Add a new entry\n");
  printf("2. Print all entries\n");
  printf("3. Delete an entry\n");
  printf("4. Save the diary to a file\n");
  printf("5. Load the diary from a file\n");
  printf("6. Quit\n");
}

// A function to get the user's input
int get_input() {
  int input;
  scanf("%d", &input);
  return input;
}

// A function to run the digital diary program
void run_diary() {
  // Create a new digital diary
  DiaryEntry* diary = NULL;
  int diary_size = 0;

  // Print a welcome message
  printf("Welcome to your digital diary!\n");

  // Loop until the user quits
  int running = 1;
  while (running) {
    // Print the menu
    print_menu();

    // Get the user's input
    int input = get_input();

    // Handle the user's input
    switch (input) {
      case 1:
        // Add a new entry
        char date[11];
        char title[51];
        char body[1001];
        printf("Enter the date (YYYY-MM-DD): ");
        scanf("%s", date);
        printf("Enter the title: ");
        scanf("%s", title);
        printf("Enter the body: ");
        scanf("%s", body);
        DiaryEntry* entry = create_entry(date, title, body);
        add_entry(&diary, &diary_size, entry);
        break;
      case 2:
        // Print all entries
        for (int i = 0; i < diary_size; i++) {
          print_entry(&diary[i]);
        }
        break;
      case 3:
        // Delete an entry
        int index;
        printf("Enter the index of the entry you want to delete: ");
        scanf("%d", &index);
        delete_entry(&diary, &diary_size, index);
        break;
      case 4:
        // Save the diary to a file
        char filename[256];
        printf("Enter the filename: ");
        scanf("%s", filename);
        save_diary(diary, diary_size, filename);
        break;
      case 5:
        // Load the diary from a file
        printf("Enter the filename: ");
        scanf("%s", filename);
        diary = load_diary(filename, &diary_size);
        break;
      case 6:
        // Quit
        running = 0;
        break;
      default:
        // Invalid input
        printf("Invalid input. Please try again.\n");
        break;
    }
  }

  // Free the memory allocated for the diary
  free(diary);
}

int main() {
  // Run the digital diary program
  run_diary();

  return 0;
}