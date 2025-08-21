//GEMINI-pro DATASET v1.0 Category: System administration ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <dirent.h>

int main() {
  // The case of the missing file
  char *filename = "suspicious_file.txt";
  struct stat file_info;

  // Elementary, my dear Watson! Does the file exist?
  if (stat(filename, &file_info) == -1) {
    printf("The file '%s' is nowhere to be found!\n", filename);
    return EXIT_FAILURE;
  }

  // Deduce the file's permissions
  printf("File '%s' permissions: ", filename);
  if (file_info.st_mode & S_IRUSR) printf("readable by user");
  if (file_info.st_mode & S_IWUSR) printf(", writable by user");
  if (file_info.st_mode & S_IXUSR) printf(", executable by user");
  if (file_info.st_mode & S_IRGRP) printf(", readable by group");
  if (file_info.st_mode & S_IWGRP) printf(", writable by group");
  if (file_info.st_mode & S_IXGRP) printf(", executable by group");
  if (file_info.st_mode & S_IROTH) printf(", readable by others");
  if (file_info.st_mode & S_IWOTH) printf(", writable by others");
  if (file_info.st_mode & S_IXOTH) printf(", executable by others");
  printf("\n");

  // Inspect the directory
  char *directory = "/tmp";
  DIR *dirp;
  struct dirent *dp;
  dirp = opendir(directory);
  if (dirp) {
    printf("Contents of directory '%s':\n", directory);
    while ((dp = readdir(dirp)) != NULL) {
      printf("  %s\n", dp->d_name);
    }
    closedir(dirp);
  } else {
    printf("Could not open directory '%s'.\n", directory);
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}