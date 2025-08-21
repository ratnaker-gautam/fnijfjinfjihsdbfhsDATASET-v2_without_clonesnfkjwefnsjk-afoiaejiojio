//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SUBSCRIBERS 1000
#define SUBSCRIBER_NAME_LENGTH 50
#define EMAIL_ADDRESS_LENGTH 100

typedef struct Subscriber {
    char name[SUBSCRIBER_NAME_LENGTH];
    char email[EMAIL_ADDRESS_LENGTH];
    time_t subscription_date;
} Subscriber;

void MysticMail_InitList(Subscriber* list) {
    int i;
    for (i = 0; i < MAX_SUBSCRIBERS; i++) {
        list[i].subscription_date = 0;
    }
}

void MysticMail_AddSubscriber(Subscriber* list, const char* name, const char* email) {
    int i;
    for (i = 0; i < MAX_SUBSCRIBERS; i++) {
        if (list[i].subscription_date == 0) {
            strcpy(list[i].name, name);
            strcpy(list[i].email, email);
            list[i].subscription_date = time(NULL);
            break;
        }
    }
}

void MysticMail_SendMessage(Subscriber* list, int num_subscribers, const char* message) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        printf("%s <%s> received the message: %s\n", list[i].name, list[i].email, message);
    }
}

int main() {
    int i;
    Subscriber list[MAX_SUBSCRIBERS];
    const char* subscriber_name = "John Doe";
    const char* subscriber_email = "john.doe@example.com";
    const char* message = "Greetings, MysticMail subscribers!";

    MysticMail_InitList(list);
    MysticMail_AddSubscriber(list, subscriber_name, subscriber_email);

    for (i = 0; i < 5; i++) {
        const char* new_subscriber_name = "Mystic Subscriber";
        const char* new_subscriber_email = "mystic_subscriber@mystery.com";
        MysticMail_AddSubscriber(list, new_subscriber_name, new_subscriber_email);
    }

    int num_subscribers = 6;
    MysticMail_SendMessage(list, num_subscribers, message);

    return 0;
}