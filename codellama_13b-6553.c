//Code Llama-13B DATASET v1.0 Category: File Backup System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>

#define BACKUP_DIR "backup"
#define MAX_FILE_SIZE 10000000 // 10 MB
#define MAX_BACKUP_FILES 5

void backup_files(const char *path) {
  DIR *dir;
  struct dirent *entry;
  struct stat file_info;
  char file_path[256];
  int i = 0;

  if (!(dir = opendir(path))) {
    perror("Could not open directory");
    exit(1);
  }

  while ((entry = readdir(dir)) != NULL) {
    if (entry->d_type == DT_REG) { // regular file
      if (stat(entry->d_name, &file_info) == -1) {
        perror("Could not stat file");
        continue;
      }

      if (file_info.st_size <= MAX_FILE_SIZE) {
        snprintf(file_path, sizeof(file_path), "%s/%s", path, entry->d_name);
        backup_file(file_path, BACKUP_DIR);
        i++;
      }
    }
  }

  closedir(dir);

  if (i > MAX_BACKUP_FILES) {
    printf("Too many files to backup, please reduce the number of files in the directory.\n");
    exit(1);
  }
}

void backup_file(const char *file_path, const char *backup_dir) {
  FILE *fp;
  FILE *bfp;
  char backup_file_path[256];
  char buffer[1024];
  size_t bytes_read;
  size_t bytes_written;

  if (!(fp = fopen(file_path, "rb"))) {
    perror("Could not open file");
    exit(1);
  }

  snprintf(backup_file_path, sizeof(backup_file_path), "%s/%s", backup_dir, file_path);
  if (!(bfp = fopen(backup_file_path, "wb"))) {
    perror("Could not open backup file");
    exit(1);
  }

  while ((bytes_read = fread(buffer, 1, sizeof(buffer), fp)) > 0) {
    bytes_written = fwrite(buffer, 1, bytes_read, bfp);
    if (bytes_written < bytes_read) {
      perror("Could not write to backup file");
      exit(1);
    }
  }

  fclose(fp);
  fclose(bfp);
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <directory>\n", argv[0]);
    exit(1);
  }

  backup_files(argv[1]);

  return 0;
}