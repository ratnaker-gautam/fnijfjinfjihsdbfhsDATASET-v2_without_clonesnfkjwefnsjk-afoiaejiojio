//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_EMAILS 100
#define EMAIL_LENGTH 256

typedef struct {
    char emails[MAX_EMAILS][EMAIL_LENGTH];
    int count;
    pthread_mutex_t lock;
} MailingList;

MailingList mailingList;

void* addEmail(void* email) {
    pthread_mutex_lock(&mailingList.lock);

    if (mailingList.count < MAX_EMAILS) {
        strncpy(mailingList.emails[mailingList.count], (char*) email, EMAIL_LENGTH);
        mailingList.count++;
        printf("Added: %s\n", (char*) email);
    } else {
        printf("Mailing list is full. Unable to add: %s\n", (char*) email);
    }

    pthread_mutex_unlock(&mailingList.lock);
    return NULL;
}

void* removeEmail(void* email) {
    pthread_mutex_lock(&mailingList.lock);

    for (int i = 0; i < mailingList.count; ++i) {
        if (strcmp(mailingList.emails[i], (char*) email) == 0) {
            printf("Removed: %s\n", (char*) email);
            for (int j = i; j < mailingList.count - 1; ++j) {
                strcpy(mailingList.emails[j], mailingList.emails[j + 1]);
            }
            mailingList.count--;
            break;
        }
    }

    pthread_mutex_unlock(&mailingList.lock);
    return NULL;
}

void* displayList(void* arg) {
    pthread_mutex_lock(&mailingList.lock);

    printf("Mailing List:\n");
    for (int i = 0; i < mailingList.count; ++i) {
        printf("%s\n", mailingList.emails[i]);
    }

    pthread_mutex_unlock(&mailingList.lock);
    return NULL;
}

int main() {
    pthread_mutex_init(&mailingList.lock, NULL);
    mailingList.count = 0;

    pthread_t threads[10];
    int tIndex = 0;
    
    char* emailsToAdd[] = {
        "example1@example.com",
        "example2@example.com",
        "example3@example.com",
        "example4@example.com"
    };

    for (int i = 0; i < 4; ++i) {
        pthread_create(&threads[tIndex++], NULL, addEmail, (void*)emailsToAdd[i]);
    }

    sleep(1); // Let some time for addition before displaying

    pthread_create(&threads[tIndex++], NULL, displayList, NULL);

    sleep(1); // Wait to ensure display happens after all additions

    char* emailsToRemove[] = {
        "example2@example.com",
        "example4@example.com"
    };

    for (int i = 0; i < 2; ++i) {
        pthread_create(&threads[tIndex++], NULL, removeEmail, (void*)emailsToRemove[i]);
    }
    
    sleep(1); // Wait before displaying again

    pthread_create(&threads[tIndex++], NULL, displayList, NULL);

    for (int i = 0; i < tIndex; ++i) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&mailingList.lock);
    return 0;
}