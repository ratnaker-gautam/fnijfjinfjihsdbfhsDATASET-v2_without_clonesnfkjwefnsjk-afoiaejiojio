//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBSCRIBERS 1000

typedef struct {
    char name[50];
    char email[100];
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

void display_subscribers() {
    int i;
    printf("\nSubscribers:\n");
    for (i = 0; i < num_subscribers; i++) {
        printf("%d. %s <%s>\n", i + 1, subscribers[i].name, subscribers[i].email);
    }
}

void add_subscriber(const char *name, const char *email) {
    if (num_subscribers >= MAX_SUBSCRIBERS) {
        printf("Error: Maximum number of subscribers reached.\n");
        return;
    }

    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    num_subscribers++;

    save_subscribers();
}

void remove_subscriber(int index) {
    if (index < 1 || index > num_subscribers) {
        printf("Error: Invalid index.\n");
        return;
    }

    int i;
    for (i = index; i < num_subscribers; i++) {
        subscribers[i - 1] = subscribers[i];
    }
    num_subscribers--;

    save_subscribers();
}

void save_subscribers() {
    FILE *file = fopen("subscribers.txt", "w");
    if (file == NULL) {
        printf("Error: Unable to open file for writing.\n");
        return;
    }

    for (int i = 0; i < num_subscribers; i++) {
        fprintf(file, "%s,%s\n", subscribers[i].name, subscribers[i].email);
    }

    fclose(file);
}

void load_subscribers() {
    FILE *file = fopen("subscribers.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open file for reading.\n");
        return;
    }

    fscanf(file, "%*s"); // Skip the first header line

    for (int i = 0; i < MAX_SUBSCRIBERS; i++) {
        if (fscanf(file, "%[^,],%s\n", subscribers[i].name, subscribers[i].email) != 2) {
            break;
        }
        num_subscribers++;
    }

    fclose(file);
}

int main() {
    load_subscribers();

    int choice;
    char name[50], email[100];

    while (1) {
        printf("\n1. Add subscriber\n2. Remove subscriber\n3. Display subscribers\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter email: ");
                scanf("%s", email);
                add_subscriber(name, email);
                break;
            case 2:
                printf("Enter index: ");
                int index;
                scanf("%d", &index);
                remove_subscriber(index);
                break;
            case 3:
                display_subscribers();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}