//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Retro style ASCII art for the scanner */
static char *ascii_art =
" _    _          ____           _ _     \n"
"(_)  | |__  _ __/ ___|_________(_) |__  \n"
" | |__| '_ \\| '__\\___ \\ ________| | '_ \\ \n"
" |  __| | | | |   ___) |_____   _| | | | |\n"
" | |  | |_| | |  |_____|     | | | |_| |_\n"
" |_|   \\___/|_|         |_|___|_| \\___/";

/* Virus signature database */
static char *virus_signatures[] = {
  "EICAR_TEST_FILE",
  "W32.Nimda.A",
  "W32.Sober.C",
  "W32.Mydoom.A",
  "W32.Bagle.B",
  "W32.Sasser.A",
  "W32.Blaster.A",
  "W32.Spybot.A",
  "W32.Yaha.A",
  "W32.Netsky.A"
};

/* Function to scan a file for virus signatures */
int scan_file(char *filename) {
  FILE *file;
  char buffer[1024];
  int i;

  /* Open the file */
  file = fopen(filename, "r");
  if (file == NULL) {
    perror("Error opening file");
    return -1;
  }

  /* Read the file contents into a buffer */
  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    /* Check the buffer for virus signatures */
    for (i = 0; i < sizeof(virus_signatures) / sizeof(char *); i++) {
      if (strstr(buffer, virus_signatures[i]) != NULL) {
        printf("Virus found: %s\n", virus_signatures[i]);
        fclose(file);
        return 1;
      }
    }
  }

  /* Close the file */
  fclose(file);

  /* No virus found */
  return 0;
}

/* Function to display the ASCII art */
void display_ascii_art() {
  printf("%s\n", ascii_art);
}

/* Main function */
int main(int argc, char *argv[]) {
  int i;

  /* Display the ASCII art */
  display_ascii_art();

  /* Check if a file was specified */
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  /* Scan the file for viruses */
  for (i = 1; i < argc; i++) {
    if (scan_file(argv[i]) != 0) {
      return 1;
    }
  }

  /* No viruses found */
  printf("No viruses found.\n");

  return 0;
}