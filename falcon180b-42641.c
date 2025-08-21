//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 200

struct diary_entry {
    time_t timestamp;
    char entry[MAX_ENTRY_LENGTH];
};

struct diary_t {
    int num_entries;
    struct diary_entry entries[MAX_ENTRIES];
};

static void *diary_thread(void *arg) {
    struct diary_t *diary = arg;

    while(1) {
        sleep(5); // Wait for 5 seconds

        time_t now = time(NULL);
        struct tm *tm = localtime(&now);

        char date_str[20];
        strftime(date_str, sizeof(date_str), "%Y-%m-%d %H:%M:%S", tm);

        printf("Diary entry for %s:\n", date_str);
        fflush(stdout);

        int num_entries = diary->num_entries;
        for(int i=0; i<num_entries; i++) {
            printf("%s\n", diary->entries[i].entry);
        }
    }

    return NULL;
}

static void add_entry(struct diary_t *diary, char *entry) {
    diary->entries[diary->num_entries].timestamp = time(NULL);
    strncpy(diary->entries[diary->num_entries].entry, entry, MAX_ENTRY_LENGTH);
    diary->num_entries++;
}

int main() {
    struct diary_t diary;
    diary.num_entries = 0;

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, diary_thread, &diary);

    while(1) {
        char entry[MAX_ENTRY_LENGTH];
        printf("Enter your diary entry:\n");
        fgets(entry, MAX_ENTRY_LENGTH, stdin);

        add_entry(&diary, entry);
    }

    return 0;
}