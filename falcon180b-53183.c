//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100
#define MAX_MSG_LEN 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    time_t join_time;
} Subscriber;

void add_subscriber(Subscriber *list, int *num_subscribers, char *name, char *email) {
    strcpy(list[*num_subscribers].name, name);
    strcpy(list[*num_subscribers].email, email);
    list[*num_subscribers].join_time = time(NULL);
    (*num_subscribers)++;
}

int compare_subscribers(const void *a, const void *b) {
    Subscriber *sub_a = (Subscriber *)a;
    Subscriber *sub_b = (Subscriber *)b;

    return strcmp(sub_a->name, sub_b->name);
}

void send_message(Subscriber *list, int num_subscribers, char *subject, char *message) {
    printf("Sending message with subject: %s\n", subject);
    printf("To %d subscribers:\n", num_subscribers);

    for (int i = 0; i < num_subscribers; i++) {
        printf("%s <%s>\n", list[i].name, list[i].email);
    }
}

int main() {
    Subscriber list[100];
    int num_subscribers = 0;

    add_subscriber(list, &num_subscribers, "John Doe", "john@example.com");
    add_subscriber(list, &num_subscribers, "Jane Smith", "jane@example.com");

    qsort(list, num_subscribers, sizeof(Subscriber), compare_subscribers);

    send_message(list, num_subscribers, "A Love Letter", "My dearest subscribers,\n\nI hope this message finds you well. I wanted to take a moment to express my gratitude for your support and interest in my mailing list. Your presence means the world to me, and I cherish every moment we share together.\n\nWith love and appreciation,\nYour humble list manager");

    return 0;
}