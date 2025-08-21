//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024
#define MAX_FILES 100

typedef struct file_info {
  char *name;
  long size;
  char *data;
} file_info;

file_info files[MAX_FILES];
int num_files = 0;

void add_file(char *name, long size, char *data) {
  if (num_files >= MAX_FILES) {
    printf("Error: too many files\n");
    return;
  }

  files[num_files].name = strdup(name);
  files[num_files].size = size;
  files[num_files].data = malloc(size);
  memcpy(files[num_files].data, data, size);
  num_files++;
}

void remove_file(char *name) {
  int i;

  for (i = 0; i < num_files; i++) {
    if (strcmp(files[i].name, name) == 0) {
      free(files[i].name);
      free(files[i].data);
      memmove(&files[i], &files[i + 1], (num_files - i - 1) * sizeof(file_info));
      num_files--;
      return;
    }
  }

  printf("Error: file not found\n");
}

void list_files() {
  int i;

  for (i = 0; i < num_files; i++) {
    printf("%s (%ld bytes)\n", files[i].name, files[i].size);
  }
}

void backup_files() {
  int i;
  FILE *fp;

  fp = fopen("backup.dat", "wb");
  if (fp == NULL) {
    printf("Error: could not open backup file\n");
    return;
  }

  for (i = 0; i < num_files; i++) {
    fwrite(&files[i].size, sizeof(long), 1, fp);
    fwrite(files[i].data, files[i].size, 1, fp);
  }

  fclose(fp);
}

void restore_files() {
  int i;
  FILE *fp;
  long size;
  char *data;

  fp = fopen("backup.dat", "rb");
  if (fp == NULL) {
    printf("Error: could not open backup file\n");
    return;
  }

  while (fread(&size, sizeof(long), 1, fp) == 1) {
    data = malloc(size);
    if (data == NULL) {
      printf("Error: could not allocate memory\n");
      fclose(fp);
      return;
    }

    fread(data, size, 1, fp);
    add_file("", size, data);
  }

  fclose(fp);
}

int main() {
  char buf[BUF_SIZE];
  char *command;
  char *args;
  int i;

  while (1) {
    printf("> ");
    fgets(buf, BUF_SIZE, stdin);

    command = strtok(buf, " ");
    if (command == NULL) {
      continue;
    }

    args = strtok(NULL, "");
    if (strcmp(command, "add") == 0) {
      char *name = strtok(args, " ");
      long size = atol(strtok(NULL, " "));
      char *data = strtok(NULL, "");
      add_file(name, size, data);
    } else if (strcmp(command, "remove") == 0) {
      char *name = strtok(args, "");
      remove_file(name);
    } else if (strcmp(command, "list") == 0) {
      list_files();
    } else if (strcmp(command, "backup") == 0) {
      backup_files();
    } else if (strcmp(command, "restore") == 0) {
      restore_files();
    } else if (strcmp(command, "quit") == 0) {
      break;
    } else {
      printf("Error: unknown command\n");
    }
  }

  for (i = 0; i < num_files; i++) {
    free(files[i].name);
    free(files[i].data);
  }

  return 0;
}