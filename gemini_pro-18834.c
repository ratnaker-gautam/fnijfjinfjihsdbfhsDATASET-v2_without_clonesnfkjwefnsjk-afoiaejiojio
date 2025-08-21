//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

typedef struct logEntry {
  time_t timestamp;
  char *message;
} logEntry;

typedef struct logger {
  FILE *logFile;
  int maxEntries;
  int numEntries;
  logEntry *entries;
} logger;

logger *createLogger(char *filename, int maxEntries) {
  logger *l = malloc(sizeof(logger));
  l->logFile = fopen(filename, "w");
  l->maxEntries = maxEntries;
  l->numEntries = 0;
  l->entries = malloc(maxEntries * sizeof(logEntry));
  return l;
}

void logMessage(logger *l, char *message, ...) {
  if (l->numEntries == l->maxEntries) {
    printf("Log is full, oldest entry will be overwritten\n");
    memmove(l->entries, l->entries + 1, (l->numEntries - 1) * sizeof(logEntry));
    l->numEntries--;
  }

  va_list args;
  va_start(args, message);
  vasprintf(&(l->entries[l->numEntries].message), message, args);
  va_end(args);

  l->entries[l->numEntries].timestamp = time(NULL);
  l->numEntries++;
}

void printLog(logger *l) {
  for (int i = 0; i < l->numEntries; i++) {
    printf("%s: %s\n", ctime(&(l->entries[i].timestamp)), l->entries[i].message);
  }
}

void destroyLogger(logger *l) {
  for (int i = 0; i < l->numEntries; i++) {
    free(l->entries[i].message);
  }
  free(l->entries);
  fclose(l->logFile);
  free(l);
}

int main() {
  logger *l = createLogger("log.txt", 100);

  logMessage(l, "System started");
  logMessage(l, "User logged in");
  logMessage(l, "File opened");
  logMessage(l, "File closed");
  logMessage(l, "User logged out");

  printLog(l);

  destroyLogger(l);

  return 0;
}