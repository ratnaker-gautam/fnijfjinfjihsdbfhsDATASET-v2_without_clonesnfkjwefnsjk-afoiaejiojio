//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define EVENT_BUFFER_SIZE (1024 * 10)

typedef struct {
    time_t timestamp;
    char src[50];
    char dst[50];
    char message[256];
} event_t;

static event_t events[MAX_EVENTS];
static int head = 0;
static int tail = 0;

void log_event(const char* src, const char* dst, const char* message) {
    event_t* e = &events[tail];
    e->timestamp = time(NULL);
    strcpy(e->src, src);
    strcpy(e->dst, dst);
    strcpy(e->message, message);
    tail = (tail + 1) % MAX_EVENTS;
    if (tail == head) {
        head = (head + 1) % MAX_EVENTS;
    }
}

void print_events() {
    int i;
    for (i = head; i != tail; i = (i + 1) % MAX_EVENTS) {
        event_t* e = &events[i];
        printf("%s %s %s\n",
            ctime(&e->timestamp),
            e->src,
            e->dst
        );
    }
}

int main() {
    log_event("localhost", "127.0.0.1", "connect");
    log_event("localhost", "127.0.0.2", "disconnect");
    log_event("localhost", "127.0.0.3", "message");
    log_event("localhost", "127.0.0.4", "error");
    print_events();
    return 0;
}