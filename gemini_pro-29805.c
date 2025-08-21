//GEMINI-pro DATASET v1.0 Category: Music Library Management System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A struct for storing music library data
typedef struct {
  char *title;
  char *artist;
  int year;
  char *genre;
} MusicLibraryEntry;

// A linked list for storing music library entries
typedef struct MusicLibraryEntryNode {
  MusicLibraryEntry data;
  struct MusicLibraryEntryNode *next;
} MusicLibraryEntryNode;

// A struct for storing the music library
typedef struct {
  MusicLibraryEntryNode *head;
  MusicLibraryEntryNode *tail;
  int size;
} MusicLibrary;

// Creates a new music library
MusicLibrary *createMusicLibrary() {
  MusicLibrary *library = malloc(sizeof(MusicLibrary));
  library->head = NULL;
  library->tail = NULL;
  library->size = 0;
  return library;
}

// Adds a music library entry to the music library
void addMusicLibraryEntry(MusicLibrary *library, MusicLibraryEntry entry) {
  MusicLibraryEntryNode *new_node = malloc(sizeof(MusicLibraryEntryNode));
  new_node->data = entry;
  new_node->next = NULL;

  if (library->tail == NULL) {
    library->head = new_node;
  } else {
    library->tail->next = new_node;
  }

  library->tail = new_node;
  library->size++;
}

// Removes a music library entry from the music library
void removeMusicLibraryEntry(MusicLibrary *library, MusicLibraryEntry entry) {
  MusicLibraryEntryNode *curr = library->head;
  MusicLibraryEntryNode *prev = NULL;

  while (curr != NULL) {
    if (strcmp(curr->data.title, entry.title) == 0 && strcmp(curr->data.artist, entry.artist) == 0 &&
        strcmp(curr->data.genre, entry.genre) == 0) {
      if (prev == NULL) {
        library->head = curr->next;
      } else {
        prev->next = curr->next;
      }

      free(curr);
      library->size--;
      return;
    }

    prev = curr;
    curr = curr->next;
  }
}

// Prints the music library
void printMusicLibrary(MusicLibrary *library) {
  MusicLibraryEntryNode *curr = library->head;

  while (curr != NULL) {
    printf("Title: %s\n", curr->data.title);
    printf("Artist: %s\n", curr->data.artist);
    printf("Year: %d\n", curr->data.year);
    printf("Genre: %s\n\n", curr->data.genre);

    curr = curr->next;
  }
}

// Frees the memory allocated for the music library
void freeMusicLibrary(MusicLibrary *library) {
  MusicLibraryEntryNode *curr = library->head;

  while (curr != NULL) {
    MusicLibraryEntryNode *next = curr->next;
    free(curr);
    curr = next;
  }

  free(library);
}

int main() {
  // Create a new music library
  MusicLibrary *library = createMusicLibrary();

  // Add some music library entries to the music library
  MusicLibraryEntry entry1 = {"The Dark Side of the Moon", "Pink Floyd", 1973, "Progressive rock"};
  MusicLibraryEntry entry2 = {"The Wall", "Pink Floyd", 1979, "Progressive rock"};
  MusicLibraryEntry entry3 = {"The Joshua Tree", "U2", 1987, "Rock"};
  MusicLibraryEntry entry4 = {"Achtung Baby", "U2", 1991, "Alternative rock"};

  addMusicLibraryEntry(library, entry1);
  addMusicLibraryEntry(library, entry2);
  addMusicLibraryEntry(library, entry3);
  addMusicLibraryEntry(library, entry4);

  // Print the music library
  printf("Music Library:\n\n");
  printMusicLibrary(library);

  // Remove a music library entry from the music library
  removeMusicLibraryEntry(library, entry2);

  // Print the music library again
  printf("\nMusic Library after removing The Wall:\n\n");
  printMusicLibrary(library);

  // Free the memory allocated for the music library
  freeMusicLibrary(library);

  return 0;
}