//Falcon-180B DATASET v1.0 Category: Memory management ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char *data;
    int size;
} String;

void init_string(String *str) {
    str->data = NULL;
    str->size = 0;
}

void free_string(String *str) {
    if (str->data) {
        free(str->data);
        str->data = NULL;
    }
}

void resize_string(String *str, int new_size) {
    char *new_data = realloc(str->data, new_size * sizeof(char));
    if (new_data) {
        str->data = new_data;
        str->size = new_size;
    } else {
        printf("Error: Failed to resize string.\n");
    }
}

void append_string(String *str, char c) {
    if (str->size >= MAX_SIZE) {
        printf("Error: String is full.\n");
        return;
    }
    str->data = realloc(str->data, (str->size + 1) * sizeof(char));
    if (str->data) {
        str->data[str->size++] = c;
    } else {
        printf("Error: Failed to append to string.\n");
    }
}

int main() {
    String str;
    init_string(&str);

    int choice;
    do {
        printf("1. Append character\n");
        printf("2. Resize string\n");
        printf("3. Print string\n");
        printf("4. Free string\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char c;
                printf("Enter character to append: ");
                scanf(" %c", &c);
                append_string(&str, c);
                break;
            case 2:
                int new_size;
                printf("Enter new size of string: ");
                scanf("%d", &new_size);
                resize_string(&str, new_size);
                break;
            case 3:
                printf("Current string: %s\n", str.data);
                break;
            case 4:
                free_string(&str);
                break;
            case 0:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}