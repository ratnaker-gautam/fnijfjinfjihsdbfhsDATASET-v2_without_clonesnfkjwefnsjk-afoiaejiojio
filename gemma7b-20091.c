//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_HOSTS 10
#define MAX_CHECKS_PER_HOST 5

typedef struct Host {
  char name[255];
  char checks[MAX_CHECKS_PER_HOST][255];
  int numChecks;
} Host;

Host hosts[MAX_HOSTS];

void readHosts(void) {
  FILE *fp = fopen("hosts.conf", "r");
  if (!fp) {
    return;
  }

  char line[255];
  int i = 0;
  while (fgets(line, 255, fp) != NULL) {
    Host *host = &hosts[i];
    strcpy(host->name, line);

    char *checks = host->checks;
    char *check = strtok(line, ",");
    int j = 0;
    while (check) {
      strcpy(checks[j], check);
      checks++;
      check = strtok(NULL, ",");
      j++;
    }

    host->numChecks = j;
    i++;
  }

  fclose(fp);
}

int main(void) {
  readHosts();

  for (int i = 0; i < MAX_HOSTS; i++) {
    Host *host = &hosts[i];

    printf("Host: %s\n", host->name);

    for (int j = 0; j < host->numChecks; j++) {
      printf("  Check: %s\n", host->checks[j]);
    }
  }

  return 0;
}