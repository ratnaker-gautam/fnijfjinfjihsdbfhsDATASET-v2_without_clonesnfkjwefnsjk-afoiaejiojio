//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <err.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <regex.h>

#define MAX_EVENTS 1024
#define MAX_EVENT_SIZE 1024

struct event {
  char *msg;
  int timestamp;
};

struct ids {
  regex_t *regexes;
  int num_regexes;
};

int compare_events(const void *a, const void *b) {
  struct event *ea = (struct event *)a;
  struct event *eb = (struct event *)b;
  return ea->timestamp - eb->timestamp;
}

int main(int argc, char **argv) {
  struct ids ids;
  char *filename;
  int fd;
  char buf[MAX_EVENT_SIZE];
  struct event events[MAX_EVENTS];
  int num_events = 0;
  int i;

  if (argc != 2) {
    fprintf(stderr, "Usage: %s filename\n", argv[0]);
    exit(1);
  }

  filename = argv[1];
  fd = open(filename, O_RDONLY);
  if (fd == -1) {
    err(1, "open");
  }

  while (read(fd, buf, MAX_EVENT_SIZE) > 0) {
    struct event event;
    int timestamp;
    char *msg;

    if (sscanf(buf, "%d %s", &timestamp, msg) != 2) {
      fprintf(stderr, "Invalid event: %s\n", buf);
      continue;
    }

    event.timestamp = timestamp;
    event.msg = strdup(msg);
    events[num_events++] = event;
  }

  qsort(events, num_events, sizeof(struct event), compare_events);

  for (i = 0; i < num_events; i++) {
    int j;
    for (j = 0; j < ids.num_regexes; j++) {
      if (regexec(&ids.regexes[j], events[i].msg, 0, NULL, 0) == 0) {
        printf("Event %d (%s) matches regex %d\n", events[i].timestamp, events[i].msg, j);
      }
    }
  }

  for (i = 0; i < num_events; i++) {
    free(events[i].msg);
  }

  return 0;
}