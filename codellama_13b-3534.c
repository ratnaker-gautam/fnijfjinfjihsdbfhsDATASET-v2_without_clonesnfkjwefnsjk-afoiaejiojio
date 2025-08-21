//Code Llama-13B DATASET v1.0 Category: File system simulation ; Style: visionary
// Visionary File System Simulation Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 256
#define MAX_FILE_SIZE 1024 * 1024 // 1MB

typedef struct {
  char name[MAX_FILE_NAME_LENGTH];
  int size;
  int block_index;
  char blocks[MAX_FILE_SIZE];
} File;

typedef struct {
  int size;
  File files[MAX_FILE_NAME_LENGTH];
} FileSystem;

int main() {
  FileSystem fs;
  fs.size = 0;

  while (1) {
    char command[256];
    printf("> ");
    scanf("%s", command);

    if (strcmp(command, "create") == 0) {
      char file_name[MAX_FILE_NAME_LENGTH];
      printf("Enter file name: ");
      scanf("%s", file_name);

      File file;
      strcpy(file.name, file_name);
      file.size = 0;
      file.block_index = 0;

      if (fs.size < MAX_FILE_NAME_LENGTH) {
        fs.files[fs.size] = file;
        fs.size++;
      } else {
        printf("File system is full!\n");
      }
    } else if (strcmp(command, "delete") == 0) {
      char file_name[MAX_FILE_NAME_LENGTH];
      printf("Enter file name: ");
      scanf("%s", file_name);

      int index = -1;
      for (int i = 0; i < fs.size; i++) {
        if (strcmp(fs.files[i].name, file_name) == 0) {
          index = i;
          break;
        }
      }

      if (index != -1) {
        for (int i = index; i < fs.size - 1; i++) {
          fs.files[i] = fs.files[i + 1];
        }
        fs.size--;
      } else {
        printf("File not found!\n");
      }
    } else if (strcmp(command, "read") == 0) {
      char file_name[MAX_FILE_NAME_LENGTH];
      printf("Enter file name: ");
      scanf("%s", file_name);

      int index = -1;
      for (int i = 0; i < fs.size; i++) {
        if (strcmp(fs.files[i].name, file_name) == 0) {
          index = i;
          break;
        }
      }

      if (index != -1) {
        File file = fs.files[index];
        printf("File contents: %s\n", file.blocks);
      } else {
        printf("File not found!\n");
      }
    } else if (strcmp(command, "write") == 0) {
      char file_name[MAX_FILE_NAME_LENGTH];
      printf("Enter file name: ");
      scanf("%s", file_name);

      int index = -1;
      for (int i = 0; i < fs.size; i++) {
        if (strcmp(fs.files[i].name, file_name) == 0) {
          index = i;
          break;
        }
      }

      if (index != -1) {
        File file = fs.files[index];
        printf("Enter file contents: ");
        scanf("%s", file.blocks);
        file.size = strlen(file.blocks);
      } else {
        printf("File not found!\n");
      }
    } else if (strcmp(command, "list") == 0) {
      for (int i = 0; i < fs.size; i++) {
        printf("%s\n", fs.files[i].name);
      }
    } else if (strcmp(command, "exit") == 0) {
      break;
    } else {
      printf("Invalid command!\n");
    }
  }

  return 0;
}