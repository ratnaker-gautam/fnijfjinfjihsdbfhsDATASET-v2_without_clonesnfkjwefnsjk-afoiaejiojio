//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_ENTRIES 100

struct entry {
    char name[50];
    char phone[15];
};

struct entry phonebook[MAX_ENTRIES];
int num_entries = 0;

void add_entry(void *arg) {
    struct entry *entry = (struct entry *) arg;

    printf("Adding entry: %s (%s)\n", entry->name, entry->phone);
    if (num_entries >= MAX_ENTRIES) {
        printf("Phonebook is full!\n");
        return;
    }

    strcpy(phonebook[num_entries].name, entry->name);
    strcpy(phonebook[num_entries].phone, entry->phone);
    num_entries++;
}

void search_entry(void *arg) {
    char *name = (char *) arg;

    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            printf("Found entry: %s (%s)\n", phonebook[i].name, phonebook[i].phone);
            return;
        }
    }

    printf("Entry not found.\n");
}

int main() {
    pthread_t thread_id[2];

    struct entry entry1 = {"John", "555-1234"};
    struct entry entry2 = {"Jane", "555-5678"};

    int rc1 = pthread_create(&thread_id[0], NULL, add_entry, &entry1);
    int rc2 = pthread_create(&thread_id[1], NULL, add_entry, &entry2);

    if (rc1!= 0 || rc2!= 0) {
        printf("Error creating threads.\n");
        return 1;
    }

    pthread_join(thread_id[0], NULL);
    pthread_join(thread_id[1], NULL);

    struct entry search_name = {"John", ""};
    pthread_t search_thread_id;
    int rc3 = pthread_create(&search_thread_id, NULL, search_entry, &search_name);

    if (rc3!= 0) {
        printf("Error creating search thread.\n");
        return 1;
    }

    pthread_join(search_thread_id, NULL);

    return 0;
}