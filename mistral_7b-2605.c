//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NAME_LENGTH 50
#define MAX_LIST_SIZE 100
#define FILENAME "mailing_list.txt"

typedef struct Subscriber {
    char name[MAX_NAME_LENGTH];
    bool subscribed;
} Subscriber;

void add_subscriber(Subscriber list[], char name[]) {
    for (int i = 0; i < MAX_LIST_SIZE; i++) {
        if (!list[i].subscribed && strcmp(list[i].name, "") == 0) {
            strcpy(list[i].name, name);
            list[i].subscribed = true;
            break;
        }
    }
}

void remove_subscriber(Subscriber list[], char name[]) {
    for (int i = 0; i < MAX_LIST_SIZE; i++) {
        if (strcmp(list[i].name, name) == 0 && list[i].subscribed) {
            list[i].subscribed = false;
            strcpy(list[i].name, "");
            break;
        }
    }
}

void view_subscribers(Subscriber list[]) {
    printf("Subscribers:\n");
    for (int i = 0; i < MAX_LIST_SIZE; i++) {
        if (list[i].subscribed) {
            printf("%s\n", list[i].name);
        }
    }
}

void save_list(Subscriber list[]) {
    FILE *file = fopen(FILENAME, "w");

    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    for (int i = 0; i < MAX_LIST_SIZE; i++) {
        if (list[i].subscribed) {
            fprintf(file, "%s\n", list[i].name);
        }
    }

    fclose(file);
}

int main() {
    Subscriber list[MAX_LIST_SIZE];
    char command[10], name[MAX_NAME_LENGTH];
    bool valid_command = true;

    for (int i = 0; i < MAX_LIST_SIZE; i++) {
        strcpy(list[i].name, "");
        list[i].subscribed = false;
    }

    while (valid_command) {
        printf("Enter command (add/remove/view/save/quit): ");
        scanf("%s", command);

        switch (command[0]) {
            case 'a':
                printf("Enter name: ");
                scanf("%s", name);
                add_subscriber(list, name);
                break;

            case 'r':
                printf("Enter name: ");
                scanf("%s", name);
                remove_subscriber(list, name);
                break;

            case 'v':
                view_subscribers(list);
                break;

            case 's':
                save_list(list);
                printf("List saved.\n");
                break;

            case 'q':
                save_list(list);
                valid_command = false;
                break;

            default:
                printf("Invalid command.\n");
                valid_command = false;
        }
    }

    return 0;
}