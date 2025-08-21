//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 100
#define MAX_FILE_SIZE 1000000

// Declare the structure of a file
typedef struct {
  char name[256];
  char data[MAX_FILE_SIZE];
  size_t size;
} File;

// Declare the structure of the backup system
typedef struct {
  File files[MAX_FILES];
  int numFiles;
} BackupSystem;

// Create a new backup system
BackupSystem* createBackupSystem() {
  BackupSystem* bs = malloc(sizeof(BackupSystem));
  bs->numFiles = 0;
  return bs;
}

// Add a file to the backup system
void addFileToBackupSystem(BackupSystem* bs, File* file) {
  if (bs->numFiles >= MAX_FILES) {
    printf("Error: Backup system is full.\n");
    return;
  }

  bs->files[bs->numFiles++] = *file;
}

// Restore a file from the backup system
void restoreFileFromBackupSystem(BackupSystem* bs, char* filename) {
  for (int i = 0; i < bs->numFiles; i++) {
    if (strcmp(bs->files[i].name, filename) == 0) {
      FILE* fp = fopen(filename, "w");
      if (fp == NULL) {
        printf("Error: Could not open file %s for writing.\n", filename);
        return;
      }

      fwrite(bs->files[i].data, 1, bs->files[i].size, fp);
      fclose(fp);

      printf("File %s restored successfully.\n", filename);
      return;
    }
  }

  printf("Error: File %s not found in backup system.\n", filename);
}

// Print the contents of the backup system
void printBackupSystem(BackupSystem* bs) {
  printf("Backup system contains %d files:\n", bs->numFiles);
  for (int i = 0; i < bs->numFiles; i++) {
    printf("  %s (%ld bytes)\n", bs->files[i].name, bs->files[i].size);
  }
}

// Free the memory allocated for the backup system
void freeBackupSystem(BackupSystem* bs) {
  free(bs);
}

// Main function
int main() {
  // Create a new backup system
  BackupSystem* bs = createBackupSystem();

  // Add some files to the backup system
  File file1 = {"file1.txt", "Hello, world!", 12};
  File file2 = {"file2.txt", "This is a test file.", 20};
  File file3 = {"file3.txt", "Lorem ipsum dolor sit amet.", 28};
  addFileToBackupSystem(bs, &file1);
  addFileToBackupSystem(bs, &file2);
  addFileToBackupSystem(bs, &file3);

  // Print the contents of the backup system
  printBackupSystem(bs);

  // Restore a file from the backup system
  restoreFileFromBackupSystem(bs, "file2.txt");

  // Free the memory allocated for the backup system
  freeBackupSystem(bs);

  return 0;
}