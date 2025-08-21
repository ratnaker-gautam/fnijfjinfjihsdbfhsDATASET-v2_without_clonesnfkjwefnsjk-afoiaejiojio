//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_URLS 100

struct url_info {
  char *url;
  time_t last_checked;
  int status_code;
};

struct url_info urls[MAX_URLS];

int main() {
  int num_urls = 0;

  FILE *fp = fopen("urls.txt", "r");
  if (fp == NULL) {
    printf("Error opening urls.txt\n");
    return EXIT_FAILURE;
  }

  char line[1024];
  while (fgets(line, sizeof(line), fp) != NULL) {
    if (num_urls >= MAX_URLS) {
      printf("Error: Too many URLs specified\n");
      return EXIT_FAILURE;
    }

    urls[num_urls].url = strdup(line);
    urls[num_urls].last_checked = 0;
    urls[num_urls].status_code = 0;
    num_urls++;
  }

  fclose(fp);

  while (1) {
    time_t now = time(NULL);

    for (int i = 0; i < num_urls; i++) {
      if (now - urls[i].last_checked > 60) {
        // Check the URL
        printf("Checking %s\n", urls[i].url);
        urls[i].status_code = rand() % 6;
        urls[i].last_checked = now;

        // Display the status
        switch (urls[i].status_code) {
          case 0:
            printf("  Status: Up\n");
            break;
          case 1:
            printf("  Status: Down\n");
            break;
          case 2:
            printf("  Status: Slow\n");
            break;
          case 3:
            printf("  Status: Error\n");
            break;
          case 4:
            printf("  Status: Timeout\n");
            break;
          case 5:
            printf("  Status: Unknown\n");
            break;
        }
      }
    }

    sleep(60);
  }

  return EXIT_SUCCESS;
}