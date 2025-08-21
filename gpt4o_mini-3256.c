//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_LISTS 10
#define MAX_EMAIL_LENGTH 100
#define MAX_LIST_NAME_LENGTH 50

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    int subscribed_lists[MAX_LISTS];
} User;

typedef struct {
    char name[MAX_LIST_NAME_LENGTH];
    int subscribers[MAX_USERS];
    int subscriber_count;
} MailingList;

User users[MAX_USERS];
int user_count = 0;

MailingList mailing_lists[MAX_LISTS];
int list_count = 0;

void init_lists() {
    strcpy(mailing_lists[0].name, "Tech News");
    strcpy(mailing_lists[1].name, "Health Tips");
    strcpy(mailing_lists[2].name, "Travel Diaries");
    list_count = 3;
}

int find_user_index(const char *email) {
    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].email, email) == 0) {
            return i;
        }
    }
    return -1;
}

void add_user(const char *email) {
    if (user_count < MAX_USERS) {
        strcpy(users[user_count].email, email);
        memset(users[user_count].subscribed_lists, 0, sizeof(users[user_count].subscribed_lists));
        user_count++;
        printf("User %s added to the database.\n", email);
    } else {
        printf("User limit reached. Cannot add more users.\n");
    }
}

void subscribe_user(const char *email, const char *list_name) {
    int user_index = find_user_index(email);
    if (user_index == -1) {
        add_user(email);
        user_index = user_count - 1;
    }

    for (int i = 0; i < list_count; i++) {
        if (strcmp(mailing_lists[i].name, list_name) == 0) {
            if (users[user_index].subscribed_lists[i] == 0) {
                users[user_index].subscribed_lists[i] = 1;
                mailing_lists[i].subscribers[mailing_lists[i].subscriber_count++] = user_index;
                printf("User %s subscribed to %s.\n", email, list_name);
            } else {
                printf("User %s is already subscribed to %s.\n", email, list_name);
            }
            return;
        }
    }
    printf("Mailing list %s does not exist.\n", list_name);
}

void unsubscribe_user(const char *email, const char *list_name) {
    int user_index = find_user_index(email);
    if (user_index == -1) {
        printf("User %s does not exist.\n", email);
        return;
    }

    for (int i = 0; i < list_count; i++) {
        if (strcmp(mailing_lists[i].name, list_name) == 0) {
            if (users[user_index].subscribed_lists[i] == 1) {
                users[user_index].subscribed_lists[i] = 0;
                printf("User %s unsubscribed from %s.\n", email, list_name);
            } else {
                printf("User %s is not subscribed to %s.\n", email, list_name);
            }
            return;
        }
    }
    printf("Mailing list %s does not exist.\n", list_name);
}

void show_user_subscriptions(const char *email) {
    int user_index = find_user_index(email);
    if (user_index == -1) {
        printf("User %s does not exist.\n", email);
        return;
    }

    printf("User %s is subscribed to:\n", email);
    for (int i = 0; i < list_count; i++) {
        if (users[user_index].subscribed_lists[i] == 1) {
            printf("- %s\n", mailing_lists[i].name);
        }
    }
}

int main() {
    init_lists();

    char email[MAX_EMAIL_LENGTH], list_name[MAX_LIST_NAME_LENGTH];
    int choice;

    while (1) {
        printf("\n--- Futuristic Mailing List Manager ---\n");
        printf("1. Subscribe\n2. Unsubscribe\n3. Show Subscriptions\n4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar();  // Clear newline

        switch (choice) {
            case 1:
                printf("Enter your email: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0;  // Remove newline
                printf("Enter mailing list name: ");
                fgets(list_name, sizeof(list_name), stdin);
                list_name[strcspn(list_name, "\n")] = 0;  // Remove newline
                subscribe_user(email, list_name);
                break;
            case 2:
                printf("Enter your email: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0;  // Remove newline
                printf("Enter mailing list name: ");
                fgets(list_name, sizeof(list_name), stdin);
                list_name[strcspn(list_name, "\n")] = 0;  // Remove newline
                unsubscribe_user(email, list_name);
                break;
            case 3:
                printf("Enter your email: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0;  // Remove newline
                show_user_subscriptions(email);
                break;
            case 4:
                printf("Exiting the program...\n");
                exit(0);
            default:
                printf("Invalid option, please try again.\n");
        }
    }
    return 0;
}