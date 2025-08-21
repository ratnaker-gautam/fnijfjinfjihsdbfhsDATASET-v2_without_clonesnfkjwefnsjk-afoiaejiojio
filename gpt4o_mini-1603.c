//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Subscriber {
    char name[50];
    char email[50];
    struct Subscriber *next;
} Subscriber;

typedef struct MailingList {
    char listName[50];
    Subscriber *head;
} MailingList;

MailingList* createList(const char *name) {
    MailingList *newList = (MailingList *) malloc(sizeof(MailingList));
    if (!newList) {
        perror("Alas! Could not create list");
        exit(EXIT_FAILURE);
    }
    strcpy(newList->listName, name);
    newList->head = NULL;
    return newList;
}

void subscribe(MailingList *list, const char *name, const char *email) {
    Subscriber *newSubscriber = (Subscriber *) malloc(sizeof(Subscriber));
    if (!newSubscriber) {
        perror("Alas! Could not subscribe");
        exit(EXIT_FAILURE);
    }
    strcpy(newSubscriber->name, name);
    strcpy(newSubscriber->email, email);
    newSubscriber->next = list->head;
    list->head = newSubscriber;
    printf("O, sweet light! %s hath been added to %s with grace.\n", name, list->listName);
}

void unsubscribe(MailingList *list, const char *email) {
    Subscriber *current = list->head, *previous = NULL;
    
    while (current != NULL && strcmp(current->email, email) != 0) {
        previous = current;
        current = current->next;
    }

    if (!current) {
        printf("Alas! No subscriber with email %s found in %s.\n", email, list->listName);
        return;
    }

    if (previous == NULL) {
        list->head = current->next;
    } else {
        previous->next = current->next;
    }
    free(current);
    printf("O, woe! The email %s hath departed from %s.\n", email, list->listName);
}

void displaySubscribers(MailingList *list) {
    if (!list->head) {
        printf("Nay! The list of %s is but an empty stage.\n", list->listName);
        return;
    }
    printf("Hark! Subscribers of %s:\n", list->listName);
    Subscriber *current = list->head;
    while (current != NULL) {
        printf("  - %s (%s)\n", current->name, current->email);
        current = current->next;
    }
}

void freeMailingList(MailingList *list) {
    Subscriber *current = list->head;
    Subscriber *next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    free(list);
    printf("The stage of %s is now set for quietude, all hath been freed.\n", list->listName);
}

int main() {
    printf("O! Let us begin this tale of subscribers...\n");
    
    MailingList *starCrossedList = createList("The Star-Crossed Lovers");
    
    subscribe(starCrossedList, "Romeo Montague", "romeo@verona.com");
    subscribe(starCrossedList, "Juliet Capulet", "juliet@verona.com");
    displaySubscribers(starCrossedList);
    
    unsubscribe(starCrossedList, "romeo@verona.com");
    displaySubscribers(starCrossedList);
    
    unsubscribe(starCrossedList, "mercutio@verona.com");
    displaySubscribers(starCrossedList);
    
    freeMailingList(starCrossedList);
    
    return 0;
}