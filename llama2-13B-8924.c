//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 20
#define MAX_LIST_LEN 100

// Structure to hold the list of names
typedef struct {
    char *names[MAX_LIST_LEN];
    int len;
} name_list_t;

// Function to generate a random name
void generate_name(name_list_t *list) {
    int i;
    for (i = 0; i < MAX_LIST_LEN; i++) {
        list->names[i] = malloc(MAX_NAME_LEN * sizeof(char));
        srand(time(NULL));
        int j = rand() % MAX_NAME_LEN;
        for (int k = 0; k < j; k++) {
            list->names[i][k] = 'a' + (rand() % 26);
        }
        list->names[i][j] = '\0';
    }
}

// Function to search for a name in the list
int search_name(name_list_t *list, char *name) {
    int i, j;
    for (i = 0; i < list->len; i++) {
        for (j = 0; j < strlen(list->names[i]); j++) {
            if (list->names[i][j] == name[j]) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    name_list_t list;
    generate_name(&list);

    char query[MAX_NAME_LEN];
    printf("Enter a name to search: ");
    scanf("%19s", query);

    if (search_name(&list, query)) {
        printf("Found %s in the list!\n", query);
    } else {
        printf("Not found %s in the list.\n", query);
    }

    return 0;
}