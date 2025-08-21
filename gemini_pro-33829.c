//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#define RECURSIVE 1
#define NOT_RECURSIVE 0

void usage(char *argv[]) {
  fprintf(stderr, "Usage: %s [-r] [-f] [-o <output file>] <directory>\n", argv[0]);
  fprintf(stderr, "  -r: Recursively search the directory\n");
  fprintf(stderr, "  -f: Force overwrite of output file\n");
  fprintf(stderr, "  -o <output file>: Specify the output file\n");
  exit(1);
}

int main(int argc, char *argv[]) {
  int recursive = NOT_RECURSIVE;
  int force = 0;
  char *output_file = NULL;
  char *directory = NULL;
  int opt;

  while ((opt = getopt(argc, argv, "rfo:")) != -1) {
    switch (opt) {
      case 'r':
        recursive = RECURSIVE;
        break;
      case 'f':
        force = 1;
        break;
      case 'o':
        output_file = optarg;
        break;
      default:
        usage(argv);
        break;
    }
  }

  if (optind >= argc) {
    fprintf(stderr, "Error: No directory specified\n");
    usage(argv);
  }

  directory = argv[optind];

  // Check if the output file exists and ask for confirmation to overwrite it
  if (output_file != NULL && access(output_file, F_OK) == 0 && !force) {
    char response;

    printf("Output file '%s' already exists. Overwrite? (y/n) ", output_file);
    scanf("%c", &response);

    if (response != 'y') {
      fprintf(stderr, "Error: Output file overwrite cancelled\n");
      exit(1);
    }
  }

  // Open the output file
  FILE *output = fopen(output_file, "w");
  if (output == NULL) {
    fprintf(stderr, "Error opening output file: %s\n", strerror(errno));
    exit(1);
  }

  // Recursively search the directory for deleted files
  find_deleted_files(directory, output, recursive);

  // Close the output file
  fclose(output);

  return 0;
}

void find_deleted_files(char *directory, FILE *output, int recursive) {
  DIR *dir;
  struct dirent *dent;

  // Open the directory
  dir = opendir(directory);
  if (dir == NULL) {
    fprintf(stderr, "Error opening directory: %s\n", strerror(errno));
    return;
  }

  // Iterate over the directory entries
  while ((dent = readdir(dir)) != NULL) {
    // Skip hidden files and directories
    if (dent->d_name[0] == '.') {
      continue;
    }

    // Check if the file is deleted
    char path[PATH_MAX];
    snprintf(path, sizeof(path), "%s/%s", directory, dent->d_name);
    struct stat statbuf;
    if (lstat(path, &statbuf) == -1) {
      // Error getting file status
      fprintf(stderr, "Error getting file status: %s\n", strerror(errno));
      continue;
    }

    if (!S_ISREG(statbuf.st_mode)) {
      // File is not a regular file
      continue;
    }

    if (statbuf.st_nlink == 0) {
      // File is deleted
      fprintf(output, "%s\n", path);
    }

    // Recursively search subdirectories
    if (recursive && S_ISDIR(statbuf.st_mode)) {
      find_deleted_files(path, output, recursive);
    }
  }

  // Close the directory
  closedir(dir);
}