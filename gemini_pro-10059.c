//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: Romeo and Juliet
// A tragic file backup system

#include <stdio.h>
#include <stdlib.h>

// The Montagues (source files)
const char *montagues[] = {
  "romeo.txt",
  "juliet.txt",
  "mercutio.txt"
};

// The Capulets (backup files)
const char *capulet[] = {
  "tybalt.txt",
  "lady-capulet.txt",
  "lord-capulet.txt"
};

// The feud (backup function)
void backup(const char *source, const char *backup) {
  FILE *s, *b;
  char c;

  // Open source file
  s = fopen(source, "r");
  if (!s) {
    printf("Error opening %s\n", source);
    return;
  }

  // Open backup file
  b = fopen(backup, "w");
  if (!b) {
    printf("Error opening %s\n", backup);
    fclose(s);
    return;
  }

  // Copy source file to backup file
  while ((c = fgetc(s)) != EOF) {
    fputc(c, b);
  }

  // Close files
  fclose(s);
  fclose(b);
}

// The reconciliation (restore function)
void restore(const char *backup, const char *source) {
  FILE *b, *s;
  char c;

  // Open backup file
  b = fopen(backup, "r");
  if (!b) {
    printf("Error opening %s\n", backup);
    return;
  }

  // Open source file
  s = fopen(source, "w");
  if (!s) {
    printf("Error opening %s\n", source);
    fclose(b);
    return;
  }

  // Copy backup file to source file
  while ((c = fgetc(b)) != EOF) {
    fputc(c, s);
  }

  // Close files
  fclose(b);
  fclose(s);
}

// The tragedy (main function)
int main() {
  // Backup the Montagues
  for (int i = 0; i < sizeof(montagues) / sizeof(char*); i++) {
    backup(montagues[i], capulet[i]);
  }

  // Restore the Montagues
  for (int i = 0; i < sizeof(montagues) / sizeof(char*); i++) {
    restore(capulet[i], montagues[i]);
  }

  return 0;
}