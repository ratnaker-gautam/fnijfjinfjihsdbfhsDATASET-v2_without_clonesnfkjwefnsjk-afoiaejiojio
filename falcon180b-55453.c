//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_ENTRIES 1000
#define MAX_USERNAME_LENGTH 20
#define MAX_ENTRY_LENGTH 500

struct entry {
    char username[MAX_USERNAME_LENGTH];
    char entry[MAX_ENTRY_LENGTH];
    time_t timestamp;
};

struct user {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_USERNAME_LENGTH];
    bool logged_in;
};

struct user users[10];
struct entry entries[MAX_ENTRIES];
int num_entries = 0;

void *login_thread(void *arg) {
    char *username = (char *) arg;
    int i;

    for (i = 0; i < 10; i++) {
        if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, "password") == 0) {
            users[i].logged_in = true;
            break;
        }
    }

    if (i == 10) {
        printf("Invalid username or password.\n");
    }
}

void *write_thread(void *arg) {
    char *username = (char *) arg;
    char entry[MAX_ENTRY_LENGTH];

    printf("Enter your diary entry (max 500 characters):\n");
    fgets(entry, MAX_ENTRY_LENGTH, stdin);
    entry[strcspn(entry, "\n")] = '\0';

    time_t timestamp = time(NULL);

    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].username, username) == 0) {
            strcpy(entries[i].entry, entry);
            entries[i].timestamp = timestamp;
            break;
        }
    }

    if (i == num_entries) {
        strcpy(entries[num_entries].username, username);
        strcpy(entries[num_entries].entry, entry);
        entries[num_entries].timestamp = timestamp;
        num_entries++;
    }
}

void *read_thread(void *arg) {
    char *username = (char *) arg;
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].username, username) == 0) {
            printf("Entry #%d:\n%s\n", i+1, entries[i].entry);
        }
    }
}

int main() {
    int i;
    for (i = 0; i < 10; i++) {
        strcpy(users[i].username, "user");
        strcpy(users[i].password, "password");
        users[i].logged_in = false;
    }

    while (true) {
        printf("Enter your username:\n");
        scanf("%s", users[0].username);

        pthread_t login_thread_id;
        pthread_create(&login_thread_id, NULL, login_thread, users[0].username);

        pthread_t write_thread_id;
        pthread_create(&write_thread_id, NULL, write_thread, users[0].username);

        pthread_t read_thread_id;
        pthread_create(&read_thread_id, NULL, read_thread, users[0].username);

        pthread_join(login_thread_id, NULL);
        pthread_join(write_thread_id, NULL);
        pthread_join(read_thread_id, NULL);
    }

    return 0;
}