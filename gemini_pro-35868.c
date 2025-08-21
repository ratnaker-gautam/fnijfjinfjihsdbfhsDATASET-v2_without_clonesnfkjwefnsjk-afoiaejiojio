//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: optimized
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/inotify.h>

int main(int argc, char **argv) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <source> <destination>\n", argv[0]);
    return EXIT_FAILURE;
  }
  // Create an inotify instance.
  int fd = inotify_init();
  if (fd == -1) {
    perror("inotify_init");
    return EXIT_FAILURE;
  }
  // Add the source directory to the inotify watch list.
  int wd = inotify_add_watch(fd, argv[1], IN_CREATE | IN_DELETE | IN_MODIFY);
  if (wd == -1) {
    perror("inotify_add_watch");
    return EXIT_FAILURE;
  }
  // Loop forever, waiting for inotify events.
  while (1) {
    // Allocate a buffer to store the inotify events.
    char buffer[4096];
    // Read the inotify events from the file descriptor.
    int bytes = read(fd, buffer, sizeof(buffer));
    if (bytes == -1) {
      if (errno == EINTR) {
        continue;
      } else {
        perror("read");
        return EXIT_FAILURE;
      }
    }
    // Parse the inotify events.
    for (int i = 0; i < bytes;) {
      struct inotify_event *event = (struct inotify_event *)&buffer[i];
      // Check the event type.
      if (event->mask & IN_CREATE) {
        // A file was created.
        char destination[strlen(argv[2]) + strlen(event->name) + 2];
        sprintf(destination, "%s/%s", argv[2], event->name);
        if (link(argv[1], destination) == -1) {
          perror("link");
        }
      } else if (event->mask & IN_DELETE) {
        // A file was deleted.
        char destination[strlen(argv[2]) + strlen(event->name) + 2];
        sprintf(destination, "%s/%s", argv[2], event->name);
        if (unlink(destination) == -1) {
          perror("unlink");
        }
      } else if (event->mask & IN_MODIFY) {
        // A file was modified.
        char destination[strlen(argv[2]) + strlen(event->name) + 2];
        sprintf(destination, "%s/%s", argv[2], event->name);
        if (link(argv[1], destination) == -1) {
          perror("link");
        }
      }
      // Advance to the next event.
      i += sizeof(struct inotify_event) + event->len;
    }
  }
  return EXIT_SUCCESS;
}