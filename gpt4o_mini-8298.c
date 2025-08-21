//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_SUBSCRIBERS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
} Subscriber;

typedef struct {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int count;
    pthread_mutex_t lock;
} MailingList;

MailingList mailingList;

void* handle_user_input(void* arg);
void* send_broadcast(void* arg);
void add_subscriber(const char* name);
void remove_subscriber(const char* name);
void print_subscribers();

int main() {
    mailingList.count = 0;
    pthread_mutex_init(&mailingList.lock, NULL);

    pthread_t input_thread, broadcast_thread;
    pthread_create(&input_thread, NULL, handle_user_input, NULL);
    pthread_create(&broadcast_thread, NULL, send_broadcast, NULL);

    pthread_join(input_thread, NULL);
    pthread_join(broadcast_thread, NULL);

    pthread_mutex_destroy(&mailingList.lock);
    return 0;
}

void add_subscriber(const char* name) {
    pthread_mutex_lock(&mailingList.lock);
    if (mailingList.count < MAX_SUBSCRIBERS) {
        strncpy(mailingList.subscribers[mailingList.count].name, name, NAME_LENGTH);
        mailingList.count++;
        printf("Subscriber '%s' added.\n", name);
    } else {
        printf("Mailing list is full. Cannot add '%s'.\n", name);
    }
    pthread_mutex_unlock(&mailingList.lock);
}

void remove_subscriber(const char* name) {
    pthread_mutex_lock(&mailingList.lock);
    for (int i = 0; i < mailingList.count; i++) {
        if (strcmp(mailingList.subscribers[i].name, name) == 0) {
            printf("Subscriber '%s' removed.\n", name);
            for (int j = i; j < mailingList.count - 1; j++) {
                mailingList.subscribers[j] = mailingList.subscribers[j + 1];
            }
            mailingList.count--;
            break;
        }
    }
    pthread_mutex_unlock(&mailingList.lock);
}

void print_subscribers() {
    pthread_mutex_lock(&mailingList.lock);
    printf("Current Subscribers:\n");
    for (int i = 0; i < mailingList.count; i++) {
        printf("- %s\n", mailingList.subscribers[i].name);
    }
    pthread_mutex_unlock(&mailingList.lock);
}

void* handle_user_input(void* arg) {
    char command[100];
    while (1) {
        printf("Enter command (add <name>, remove <name>, print or quit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        if (strncmp(command, "add ", 4) == 0) {
            add_subscriber(command + 4);
        } else if (strncmp(command, "remove ", 7) == 0) {
            remove_subscriber(command + 7);
        } else if (strcmp(command, "print") == 0) {
            print_subscribers();
        } else if (strcmp(command, "quit") == 0) {
            pthread_exit(NULL);
        } else {
            printf("Unknown command: %s\n", command);
        }
    }
}

void* send_broadcast(void* arg) {
    while (1) {
        sleep(10);
        if (mailingList.count > 0) {
            printf("Sending broadcast to all subscribers...\n");
            print_subscribers();
        }
    }
}