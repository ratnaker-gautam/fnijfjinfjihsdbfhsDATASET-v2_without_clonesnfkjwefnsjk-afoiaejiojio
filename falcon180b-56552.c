//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_ENTRIES 100

struct entry {
    time_t timestamp;
    char message[256];
};

struct entry entries[MAX_ENTRIES];
int entry_count = 0;

void add_entry(char* message) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);

    strftime(message + strlen(message), 32, " %X", tm);

    entries[entry_count].timestamp = now;
    strcpy(entries[entry_count].message, message);

    entry_count++;
}

void print_entries() {
    for (int i = 0; i < entry_count; i++) {
        printf("%s\n", entries[i].message);
    }
}

void* thread_func(void* arg) {
    while (1) {
        add_entry("Hello, world!");
        sleep(1);
    }
}

int main() {
    pthread_t thread;

    pthread_create(&thread, NULL, thread_func, NULL);

    while (1) {
        print_entries();
        sleep(5);
    }

    return 0;
}