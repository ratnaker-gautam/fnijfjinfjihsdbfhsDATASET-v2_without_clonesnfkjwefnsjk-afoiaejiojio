//Falcon2-11B DATASET v1.0 Category: Antivirus scanner ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

void list_dir(char *path) {
  DIR *dir = opendir(path);
  if (dir!= NULL) {
    struct dirent *ent;
    while ((ent = readdir(dir))!= NULL) {
      printf("%s\n", ent->d_name);
    }
    closedir(dir);
  } else {
    perror("Error opening directory");
  }
}

int is_executable(char *file) {
  struct stat st;
  if (stat(file, &st)!= 0) {
    return 0;
  }
  return S_ISREG(st.st_mode) && (st.st_mode & 0111);
}

int main(int argc, char **argv) {
  if (argc!= 2) {
    printf("Usage: %s <path>\n", argv[0]);
    return 1;
  }

  list_dir(argv[1]);
  printf("Listing directory contents...\n");

  struct dirent *ent;
  DIR *dir = opendir(argv[1]);
  if (dir!= NULL) {
    while ((ent = readdir(dir))!= NULL) {
      char file_name[256];
      snprintf(file_name, sizeof(file_name), "%s/%s", argv[1], ent->d_name);
      if (is_executable(file_name)) {
        printf("Found executable file: %s\n", file_name);
      }
    }
    closedir(dir);
  } else {
    perror("Error opening directory");
  }

  return 0;
}