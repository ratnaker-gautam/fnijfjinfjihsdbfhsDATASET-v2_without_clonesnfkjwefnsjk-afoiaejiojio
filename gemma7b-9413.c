//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/inotify.h>

#define MAX_EVENTS 1024

int main()
{
    int fd, i, event_cnt = 0, mask = 0;
    char buffer[MAX_EVENTS];
    struct inotify_event *event;

    mask = IN_MODIFY | IN_CREATE | IN_DELETE;

    fd = inotify_init();
    if (fd == -1)
    {
        perror("inotify_init");
        return 1;
    }

    inotify_add_watch(fd, "/", mask);

    while (1)
    {
        event_cnt = read(fd, buffer, MAX_EVENTS);
        if (event_cnt > 0)
        {
            for (i = 0; i < event_cnt; i++)
            {
                event = (struct inotify_event *)buffer + i;

                switch (event->mask)
                {
                    case IN_MODIFY:
                        printf("File %s was modified\n", event->name);
                        break;
                    case IN_CREATE:
                        printf("File %s was created\n", event->name);
                        break;
                    case IN_DELETE:
                        printf("File %s was deleted\n", event->name);
                        break;
                }
            }
        }
    }

    return 0;
}