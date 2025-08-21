//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: mind-bending
// Welcome to the Twilight Zone of website monitoring.
// Buckle up, for this adventure will test your sanity.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// In this ethereal realm, URLs dance like shadows,
// And the passage of time becomes a twisted tapestry.
typedef struct UrlTime {
  char *url;
  time_t timestamp;
} UrlTime;

// A celestial choir of threads, each a guardian of the void,
// Watching over the flickering presence of websites.
pthread_t *threads;

// A celestial portal, where the threads dance in and out of existence,
// Witnessing the rise and fall of websites in the digital night.
void *listen(void *param) {
  // The thread's mission: to observe the heartbeat of a single URL.
  UrlTime *urlTime = (UrlTime *)param;
  while (1) {
    // Time, the elusive mistress, spins her web.
    urlTime->timestamp = time(NULL);
    // Let's tickle the website with a gentle nudge.
    char response[1024];
    FILE *fp = fopen(urlTime->url, "r");
    if (fp) {
      fgets(response, sizeof(response), fp);
      fclose(fp);
    } else {
      // The website is a phantom, lost in the digital ether.
      sprintf(response, "Website is unreachable");
    }
    // Display the website's heartbeat to the world.
    printf("%s: %s\n", urlTime->url, response);
    // The thread sleeps, its ethereal essence drifting in time and space.
    sleep(3);
  }
}

int main() {
  // In this timeless realm, a constellation of URLs beckons.
  const char *urls[] = {"www.google.com", "www.facebook.com", "www.amazon.com",
                        "www.microsoft.com", "www.apple.com"};
  const size_t numUrls = sizeof(urls) / sizeof(urls[0]);

  // Create a celestial choir of threads, each bound to a URL.
  threads = malloc(sizeof(pthread_t) * numUrls);
  UrlTime *urlTimes = malloc(sizeof(UrlTime) * numUrls);
  for (size_t i = 0; i < numUrls; i++) {
    urlTimes[i].url = strdup(urls[i]);
    urlTimes[i].timestamp = time(NULL);
    pthread_create(&threads[i], NULL, listen, &urlTimes[i]);
  }

  // The master of time, the conductor of this cosmic symphony,
  // Waits patiently for the tapestry of time to unfold.
  while (1) {
    sleep(10);
  }

  // The end of time, or just the beginning of a new era?
  for (size_t i = 0; i < numUrls; i++) {
    free(urlTimes[i].url);
  }
  free(urlTimes);
  free(threads);
  return 0;
}