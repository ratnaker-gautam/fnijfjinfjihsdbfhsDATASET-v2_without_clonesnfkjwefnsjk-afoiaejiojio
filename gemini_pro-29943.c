//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>

// Time to back up that precious data!
#define BU_SIZE 1024
#define MAX_LNAME 256

int main(int argc, char **argv) {
  if (argc < 4) {
    printf("Oh no! You didn't give me enough information. I need the original file, the file to backup, and the backup filename.\n");
    return 1;
  }

  // Let's get our file names ready for the adventure!
  char *originalFile = argv[1];
  char *backupFile = argv[2];
  char *backupFilename = argv[3];

  // Check if the original file exists. We don't want to back up a phantom, now do we?
  struct stat statbuf;
  if (stat(originalFile, &statbuf) != 0) {
    printf("Oh dear! The original file doesn't seem to be around. Check your paths again, buddy.\n");
    return 2;
  }

  // Open the files we need for this backup escapade.
  FILE *original = fopen(originalFile, "r");
  if (original == NULL) {
    printf("Yipes! I couldn't open the original file. Make sure you have the correct permissions.\n");
    return 3;
  }

  FILE *backup = fopen(backupFile, "w");
  if (backup == NULL) {
    printf("Yikes! I had a hard time opening the backup file. Check if you have the right permissions.\n");
    fclose(original);
    return 4;
  }

  // Let's create the backup filename for this adventure.
  char longName[MAX_LNAME];
  snprintf(longName, sizeof(longName), "%s_%ld.bak", backupFilename, time(NULL));

  // Now, let's transfer the contents of the original file into the backup file.
  char buffer[BU_SIZE];
  int bytesRead;
  while ((bytesRead = fread(buffer, 1, BU_SIZE, original)) > 0) {
    fwrite(buffer, 1, bytesRead, backup);
  }

  // Don't forget to close the files we opened. We're done with them for now.
  fclose(original);
  fclose(backup);

  printf("Woo-hoo! I've successfully backed up your file to %s. Rest easy, my friend!\n", longName);

  return 0;
}