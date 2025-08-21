//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Structure to represent a Diary Entry.
typedef struct DiaryEntry
{
  time_t timestamp;
  char *title;
  char *body;
} DiaryEntry;

// Array to store the Diary Entries.
DiaryEntry diary[100];

// Index of the next Diary Entry to be added.
int diarySize = 0;

// Function to create a new Diary Entry.
DiaryEntry createDiaryEntry(char *title, char *body)
{
  DiaryEntry entry;
  entry.timestamp = time(NULL);
  entry.title = strdup(title);
  entry.body = strdup(body);
  return entry;
}

// Function to add a Diary Entry to the diary.
void addDiaryEntry(DiaryEntry entry)
{
  diary[diarySize++] = entry;
}

// Function to get a Diary Entry by its index.
DiaryEntry getDiaryEntry(int index)
{
  return diary[index];
}

// Function to print a Diary Entry.
void printDiaryEntry(DiaryEntry entry)
{
  printf("** %s\n", entry.title);
  printf("   %s\n", entry.body);
  printf("   %s\n", ctime(&entry.timestamp));
}

// Function to save the diary to a file.
void saveDiary(char *filename)
{
  FILE *file = fopen(filename, "w");
  for (int i = 0; i < diarySize; i++)
  {
    DiaryEntry entry = getDiaryEntry(i);
    fprintf(file, "%ld\n%s\n%s\n", entry.timestamp, entry.title, entry.body);
  }
  fclose(file);
}

// Function to load the diary from a file.
void loadDiary(char *filename)
{
  FILE *file = fopen(filename, "r");
  while (!feof(file))
  {
    long timestamp;
    char title[100];
    char body[1000];
    fscanf(file, "%ld\n%s\n%s\n", &timestamp, title, body);
    DiaryEntry entry = createDiaryEntry(title, body);
    entry.timestamp = timestamp;
    addDiaryEntry(entry);
  }
  fclose(file);
}

// Main function.
int main()
{
  // Create some sample Diary Entries.
  DiaryEntry entry1 = createDiaryEntry("My First Day", "Today was my first day at my new job. I'm so excited to be a part of this team!");
  DiaryEntry entry2 = createDiaryEntry("My First Project", "Today I started working on my first project. I'm learning so much and I'm really enjoying it!");
  DiaryEntry entry3 = createDiaryEntry("My First Mistake", "Today I made my first mistake. I accidentally deleted a file, but I was able to recover it. Lesson learned!");

  // Add the Entries to the diary.
  addDiaryEntry(entry1);
  addDiaryEntry(entry2);
  addDiaryEntry(entry3);

  // Print the diary.
  for (int i = 0; i < diarySize; i++)
  {
    printDiaryEntry(getDiaryEntry(i));
  }

  // Save the diary to a file.
  saveDiary("diary.txt");

  // Load the diary from a file.
  loadDiary("diary.txt");

  // Print the diary again.
  for (int i = 0; i < diarySize; i++)
  {
    printDiaryEntry(getDiaryEntry(i));
  }

  return 0;
}