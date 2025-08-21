//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: modular
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/inotify.h>

#define MAX_EVENTS 1024

int main() {
  int fd, i, event_cnt, mask, wd;
  char buff[MAX_EVENTS];
  struct inotify_event *event;

  // Create an inotify file descriptor
  fd = inotify_init();
  if (fd == -1) {
    perror("inotify_init");
    return -1;
  }

  // Mask for the events we want to listen to
  mask = IN_MODIFY | IN_CREATE | IN_DELETE;

  // Watch the target directory
  wd = inotify_add_watch(fd, "/path/to/directory", mask);
  if (wd == -1) {
    perror("inotify_add_watch");
    return -1;
  }

  // Listen for events
  event_cnt = read(fd, buff, MAX_EVENTS);
  if (event_cnt > 0) {
    event = (struct inotify_event *)buff;
    for (i = 0; i < event_cnt; i++) {
      // Check if the event is for our target directory
      if (event->wd == wd) {
        // Event type
        switch (event->mask) {
          case IN_MODIFY:
            printf("File modified: %s\n", event->name);
            break;
          case IN_CREATE:
            printf("File created: %s\n", event->name);
            break;
          case IN_DELETE:
            printf("File deleted: %s\n", event->name);
            break;
        }
      }
      event++;
    }
  }

  // Close the inotify file descriptor
  inotify_rm_watch(fd, wd);
  close(fd);

  return 0;
}