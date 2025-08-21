//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Constants
#define MAX_FILES 10
#define MAX_FILE_SIZE 1024

// File structure
typedef struct File {
  char name[32];
  int size;
  char data[MAX_FILE_SIZE];
} File;

// Backup system structure
typedef struct BackupSystem {
  File files[MAX_FILES];
  int num_files;
} BackupSystem;

// Function prototypes
void add_file(BackupSystem *bs, File *file);
void remove_file(BackupSystem *bs, char *name);
void list_files(BackupSystem *bs);
void backup_files(BackupSystem *bs, char *filename);
void restore_files(BackupSystem *bs, char *filename);

// Main function
int main() {
  // Create a backup system
  BackupSystem bs;
  bs.num_files = 0;

  // Add some files to the backup system
  File file1 = {"file1.txt", 10, "Hello, world!"};
  File file2 = {"file2.txt", 20, "This is a longer file."};
  File file3 = {"file3.txt", 30, "This is an even longer file."};
  add_file(&bs, &file1);
  add_file(&bs, &file2);
  add_file(&bs, &file3);

  // List the files in the backup system
  list_files(&bs);

  // Backup the files to a file
  char *filename = "backup.dat";
  backup_files(&bs, filename);

  // Restore the files from a file
  restore_files(&bs, filename);

  // List the files in the backup system
  list_files(&bs);

  return 0;
}

// Function to add a file to the backup system
void add_file(BackupSystem *bs, File *file) {
  if (bs->num_files < MAX_FILES) {
    bs->files[bs->num_files] = *file;
    bs->num_files++;
  } else {
    printf("Error: Too many files in backup system.\n");
  }
}

// Function to remove a file from the backup system
void remove_file(BackupSystem *bs, char *name) {
  int i;
  for (i = 0; i < bs->num_files; i++) {
    if (strcmp(bs->files[i].name, name) == 0) {
      break;
    }
  }

  if (i < bs->num_files) {
    for (i; i < bs->num_files - 1; i++) {
      bs->files[i] = bs->files[i + 1];
    }
    bs->num_files--;
  } else {
    printf("Error: File not found in backup system.\n");
  }
}

// Function to list the files in the backup system
void list_files(BackupSystem *bs) {
  int i;
  for (i = 0; i < bs->num_files; i++) {
    printf("%s (%d bytes)\n", bs->files[i].name, bs->files[i].size);
  }
}

// Function to backup the files to a file
void backup_files(BackupSystem *bs, char *filename) {
  FILE *fp = fopen(filename, "wb");
  if (fp != NULL) {
    fwrite(bs, sizeof(BackupSystem), 1, fp);
    fclose(fp);
  } else {
    printf("Error: Could not open file for writing.\n");
  }
}

// Function to restore the files from a file
void restore_files(BackupSystem *bs, char *filename) {
  FILE *fp = fopen(filename, "rb");
  if (fp != NULL) {
    fread(bs, sizeof(BackupSystem), 1, fp);
    fclose(fp);
  } else {
    printf("Error: Could not open file for reading.\n");
  }
}