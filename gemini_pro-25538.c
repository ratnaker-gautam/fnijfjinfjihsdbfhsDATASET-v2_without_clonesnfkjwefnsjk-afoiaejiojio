//GEMINI-pro DATASET v1.0 Category: Disk space analyzer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>

void analyze_dir(char *dirname);
void analyze_file(char *filepath);
void print_results();

struct stat statbuf;
long long total_size = 0;
long long file_count = 0;
long long dir_count = 0;

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <dirname>\n", argv[0]);
    return EXIT_FAILURE;
  }

  analyze_dir(argv[1]);
  print_results();

  return EXIT_SUCCESS;
}

void analyze_dir(char *dirname) {
  DIR *dir;
  struct dirent *entry;

  dir = opendir(dirname);
  if (dir == NULL) {
    perror("opendir");
    return;
  }

  while ((entry = readdir(dir)) != NULL) {
    char filepath[512];
    snprintf(filepath, sizeof(filepath), "%s/%s", dirname, entry->d_name);

    if (stat(filepath, &statbuf) == -1) {
      perror("stat");
      continue;
    }

    if (S_ISDIR(statbuf.st_mode)) {
      analyze_dir(filepath);
      dir_count++;
    } else if (S_ISREG(statbuf.st_mode)) {
      analyze_file(filepath);
      file_count++;
    }
  }

  closedir(dir);
}

void analyze_file(char *filepath) {
  if (stat(filepath, &statbuf) == -1) {
    perror("stat");
    return;
  }

  total_size += statbuf.st_size;
}

void print_results() {
  printf("Total size: %lld bytes\n", total_size);
  printf("File count: %lld\n", file_count);
  printf("Directory count: %lld\n", dir_count);
}