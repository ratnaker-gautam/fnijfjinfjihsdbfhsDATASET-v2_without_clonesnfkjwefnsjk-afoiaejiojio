//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char name[100];
  int size;
  time_t timestamp;
} file;

typedef struct {
  char name[100];
  file *files;
  int num_files;
} directory;

typedef struct {
  directory *directories;
  int num_directories;
  file *files;
  int num_files;
} filesystem;

filesystem *init_filesystem() {
  filesystem *fs = malloc(sizeof(filesystem));
  fs->directories = NULL;
  fs->num_directories = 0;
  fs->files = NULL;
  fs->num_files = 0;
  return fs;
}

void free_filesystem(filesystem *fs) {
  for (int i = 0; i < fs->num_directories; i++) {
    free(fs->directories[i].name);
    for (int j = 0; j < fs->directories[i].num_files; j++) {
      free(fs->directories[i].files[j].name);
    }
    free(fs->directories[i].files);
  }
  free(fs->directories);
  for (int i = 0; i < fs->num_files; i++) {
    free(fs->files[i].name);
  }
  free(fs->files);
  free(fs);
}

directory *create_directory(filesystem *fs, char *name) {
  directory *dir = malloc(sizeof(directory));
  strcpy(dir->name, name);
  dir->files = NULL;
  dir->num_files = 0;
  fs->directories = realloc(fs->directories, (fs->num_directories + 1) * sizeof(directory));
  fs->directories[fs->num_directories++] = *dir;
  return dir;
}

file *create_file(filesystem *fs, char *name, int size) {
  file *file = malloc(sizeof(file));
  strcpy(file->name, name);
  file->size = size;
  file->timestamp = time(NULL);
  fs->files = realloc(fs->files, (fs->num_files + 1) * sizeof(file));
  fs->files[fs->num_files++] = *file;
  return file;
}

void print_filesystem(filesystem *fs) {
  for (int i = 0; i < fs->num_directories; i++) {
    printf("Directory: %s\n", fs->directories[i].name);
    for (int j = 0; j < fs->directories[i].num_files; j++) {
      printf("  File: %s (%d bytes)\n", fs->directories[i].files[j].name, fs->directories[i].files[j].size);
    }
  }
  for (int i = 0; i < fs->num_files; i++) {
    printf("File: %s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
  }
}

int main() {
  filesystem *fs = init_filesystem();

  directory *root = create_directory(fs, "root");
  directory *bin = create_directory(root, "bin");
  directory *home = create_directory(root, "home");
  directory *user = create_directory(home, "user");

  file *hello = create_file(bin, "hello", 10);
  file *world = create_file(bin, "world", 10);
  file *readme = create_file(home, "readme", 100);
  file *profile = create_file(user, "profile", 1000);

  print_filesystem(fs);

  free_filesystem(fs);

  return 0;
}