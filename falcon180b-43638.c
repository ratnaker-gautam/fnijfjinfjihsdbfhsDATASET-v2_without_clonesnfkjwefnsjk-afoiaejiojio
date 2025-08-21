//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_ENTRY_SIZE 1024
#define MAX_ENTRIES 10000

typedef struct {
    char entry[MAX_ENTRY_SIZE];
    time_t timestamp;
} Entry;

typedef struct {
    Entry entries[MAX_ENTRIES];
    int current_entry_index;
    pthread_mutex_t mutex;
} Diary;

void init_diary(Diary *diary) {
    diary->current_entry_index = 0;
    pthread_mutex_init(&diary->mutex, NULL);
}

int add_entry(Diary *diary, const char *entry) {
    if (diary->current_entry_index >= MAX_ENTRIES) {
        return -1;
    }

    pthread_mutex_lock(&diary->mutex);
    strncpy(diary->entries[diary->current_entry_index].entry, entry, MAX_ENTRY_SIZE);
    diary->entries[diary->current_entry_index].timestamp = time(NULL);
    pthread_mutex_unlock(&diary->mutex);

    diary->current_entry_index++;
    return 0;
}

int get_entry_count(Diary *diary) {
    return diary->current_entry_index;
}

int get_entry(Diary *diary, int index, char *buffer, int buffer_size) {
    if (index < 0 || index >= diary->current_entry_index) {
        return -1;
    }

    pthread_mutex_lock(&diary->mutex);
    strncpy(buffer, diary->entries[index].entry, MAX_ENTRY_SIZE);
    buffer[MAX_ENTRY_SIZE - 1] = '\0';
    pthread_mutex_unlock(&diary->mutex);

    return 0;
}

int main() {
    Diary diary;
    init_diary(&diary);

    while (1) {
        char input[MAX_ENTRY_SIZE];
        printf("Enter your diary entry: ");
        fgets(input, MAX_ENTRY_SIZE, stdin);

        if (add_entry(&diary, input) == -1) {
            printf("Diary is full.\n");
        } else {
            printf("Entry added.\n");
        }
    }

    return 0;
}