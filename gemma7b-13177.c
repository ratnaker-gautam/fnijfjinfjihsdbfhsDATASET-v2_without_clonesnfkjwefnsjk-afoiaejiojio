//Gemma-7B DATASET v1.0 Category: File Backup System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main() {
  system("clear");
  printf("Welcome to the C File Backup System!\n");
  printf("Please select an option:\n");
  printf("1. Backup a file\n");
  printf("2. Restore a file\n");
  printf("3. List backups\n");

  int choice = 0;
  scanf("%d", &choice);

  switch (choice) {
    case 1:
      backup_file();
      break;
    case 2:
      restore_file();
      break;
    case 3:
      list_backups();
      break;
    default:
      printf("Invalid choice.\n");
  }

  return 0;
}

void backup_file() {
  printf("Enter the name of the file you want to backup:");
  char filename[255];
  scanf("%s", filename);

  printf("Enter the name of the backup file:");
  char backup_filename[255];
  scanf("%s", backup_filename);

  FILE *file = fopen(filename, "r");
  FILE *backup_file = fopen(backup_filename, "w");

  if (file == NULL || backup_file == NULL) {
    printf("Error backing up the file.\n");
  } else {
    char buffer[1024];
    int read_bytes = 0;

    while ((read_bytes = fread(buffer, 1, 1024, file)) > 0) {
      fwrite(buffer, 1, read_bytes, backup_file);
    }

    fclose(file);
    fclose(backup_file);

    printf("File successfully backed up.\n");
  }
}

void restore_file() {
  printf("Enter the name of the backup file:");
  char backup_filename[255];
  scanf("%s", backup_filename);

  printf("Enter the name of the file you want to restore:");
  char filename[255];
  scanf("%s", filename);

  FILE *backup_file = fopen(backup_filename, "r");
  FILE *file = fopen(filename, "w");

  if (backup_file == NULL || file == NULL) {
    printf("Error restoring the file.\n");
  } else {
    char buffer[1024];
    int read_bytes = 0;

    while ((read_bytes = fread(buffer, 1, 1024, backup_file)) > 0) {
      fwrite(buffer, 1, read_bytes, file);
    }

    fclose(backup_file);
    fclose(file);

    printf("File successfully restored.\n");
  }
}

void list_backups() {
  system("ls -l backups");
}