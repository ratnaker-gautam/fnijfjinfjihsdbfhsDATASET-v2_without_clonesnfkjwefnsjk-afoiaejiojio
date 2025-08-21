//Gemma-7B DATASET v1.0 Category: Mailing list manager ; Style: expert-level
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct MailList {
    char **mailList;
    int size;
    int capacity;
} MailList;

MailList *createMailList() {
    MailList *list = (MailList *)malloc(sizeof(MailList));
    list->mailList = (char **)malloc(MAX_SIZE * sizeof(char *));
    list->size = 0;
    list->capacity = MAX_SIZE;
    return list;
}

void addMailToList(MailList *list, char *mail) {
    if (list->size == list->capacity) {
        expandMailList(list);
    }
    list->mailList[list->size++] = mail;
}

void expandMailList(MailList *list) {
    char **newMailList = (char **)malloc((list->capacity * 2) * sizeof(char *));
    for (int i = 0; i < list->size; i++) {
        newMailList[i] = list->mailList[i];
    }
    free(list->mailList);
    list->mailList = newMailList;
    list->capacity *= 2;
}

int main() {
    MailList *list = createMailList();
    addMailToList(list, "john@example.com");
    addMailToList(list, "jane@example.com");
    addMailToList(list, "bob@example.com");

    for (int i = 0; i < list->size; i++) {
        printf("%s\n", list->mailList[i]);
    }

    free(list->mailList);
    free(list);

    return 0;
}