//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_ENTRIES 100

struct entry {
    time_t timestamp;
    char message[200];
};

int num_entries = 0;
struct entry entries[MAX_ENTRIES];

void add_entry(char* message) {
    time_t now = time(NULL);
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }
    entries[num_entries].timestamp = now;
    strcpy(entries[num_entries].message, message);
    num_entries++;
}

void print_entries() {
    printf("Digital Diary:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", ctime(&entries[i].timestamp), entries[i].message);
    }
}

void* diary_thread(void* arg) {
    char message[200];
    while (1) {
        printf("Enter your diary entry: ");
        fgets(message, sizeof(message), stdin);
        add_entry(message);
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, diary_thread, NULL);
    while (1) {
        sleep(1);
        print_entries();
    }
    return 0;
}