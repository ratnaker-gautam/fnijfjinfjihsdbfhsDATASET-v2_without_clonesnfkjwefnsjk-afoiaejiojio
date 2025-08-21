//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LEN 1024
#define MIN_LEN 10

struct node {
    char *str;
    int len;
    struct node *next;
};

int main() {
    struct node *head = NULL;
    char line[MAX_LEN];
    int count = 0;

    // Read lines from standard input
    while (fgets(line, MAX_LEN, stdin) != NULL) {
        // Check if the line is empty or too short
        if (strlen(line) < MIN_LEN || strlen(line) > MAX_LEN) {
            continue;
        }

        // Add the line to the list
        struct node *new_node = (struct node *) malloc(sizeof(struct node));
        new_node->str = line;
        new_node->len = strlen(line);
        new_node->next = head;
        head = new_node;

        // Increment the count
        count++;
    }

    // Print the list of lines
    printf("List of lines:\n");
    struct node *current = head;
    while (current != NULL) {
        printf("%s (%d bytes)\n", current->str, current->len);
        current = current->next;
    }

    // Print the summary
    printf("Total number of lines: %d\n", count);

    // Free the memory
    struct node *temp = head;
    while (temp != NULL) {
        struct node *next = temp->next;
        free(temp);
        temp = next;
    }

    return 0;
}