//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SERVERS 10

typedef struct {
  char *hostname;
  time_t last_checked;
  int num_requests;
  int num_successful_requests;
} server_t;

server_t servers[NUM_SERVERS] = {
  {"www.google.com", 0, 0, 0},
  {"www.facebook.com", 0, 0, 0},
  {"www.amazon.com", 0, 0, 0},
  {"www.microsoft.com", 0, 0, 0},
  {"www.apple.com", 0, 0, 0},
  {"www.netflix.com", 0, 0, 0},
  {"www.youtube.com", 0, 0, 0},
  {"www.instagram.com", 0, 0, 0},
  {"www.twitter.com", 0, 0, 0},
  {"www.reddit.com", 0, 0, 0}
};

int main() {
  while (1) {
    for (int i = 0; i < NUM_SERVERS; i++) {
      // Check if the server has been checked recently.
      if (time(NULL) - servers[i].last_checked > 60) {
        // Send a request to the server.
        if (send_request(servers[i].hostname)) {
          servers[i].num_successful_requests++;
        }
        servers[i].num_requests++;
        servers[i].last_checked = time(NULL);
      }
    }

    // Calculate the average uptime for all servers.
    double average_uptime = 0;
    for (int i = 0; i < NUM_SERVERS; i++) {
      average_uptime += (double)servers[i].num_successful_requests / servers[i].num_requests;
    }
    average_uptime /= NUM_SERVERS;

    // Print the average uptime to the console.
    printf("Average uptime: %.2f%%\n", average_uptime * 100);

    // Sleep for 60 seconds.
    sleep(60);
  }

  return 0;
}

int send_request(char *hostname) {
  // Send a request to the specified hostname.
  // Return 1 if the request was successful, 0 otherwise.
}