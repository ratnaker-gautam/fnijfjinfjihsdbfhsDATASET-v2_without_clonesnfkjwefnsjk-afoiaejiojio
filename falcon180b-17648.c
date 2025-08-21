//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *data;
    int size;
} String;

void init(String *s) {
    s->data = (char *)malloc(MAX_SIZE * sizeof(char));
    s->size = 0;
    s->data[0] = '\0';
}

void append(String *s, char c) {
    if (s->size >= MAX_SIZE - 1) {
        fprintf(stderr, "String is full.\n");
        exit(1);
    }
    s->data[s->size++] = c;
    s->data[s->size] = '\0';
}

int search(String s, char c) {
    int i;
    for (i = 0; i < s.size; i++) {
        if (s.data[i] == c) {
            return 1;
        }
    }
    return 0;
}

int main() {
    String s;
    init(&s);
    int choice, found = 0;

    do {
        printf("Enter your choice:\n");
        printf("1. Append character\n");
        printf("2. Search character\n");
        printf("3. Display string\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char ch;
            printf("Enter character to append: ");
            scanf(" %c", &ch);
            append(&s, ch);
            printf("Character appended.\n");
            break;

        case 2:
            char searchChar;
            printf("Enter character to search: ");
            scanf(" %c", &searchChar);
            found = search(s, searchChar);

            if (found) {
                printf("Character found.\n");
            } else {
                printf("Character not found.\n");
            }
            break;

        case 3:
            printf("String: %s\n", s.data);
            break;

        case 4:
            exit(0);

        default:
            fprintf(stderr, "Invalid choice.\n");
        }
    } while (1);

    return 0;
}