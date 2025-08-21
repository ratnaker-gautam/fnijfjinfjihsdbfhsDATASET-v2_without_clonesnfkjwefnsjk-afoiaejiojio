//GEMINI-pro DATASET v1.0 Category: Palindrome Checker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    char c;
    struct node *next;
} node_t;

node_t *create_node(char c) {
    node_t *new_node = malloc(sizeof(node_t));
    if (new_node == NULL) {
        return NULL;
    }
    new_node->c = c;
    new_node->next = NULL;
    return new_node;
}

void free_list(node_t *head) {
    while (head != NULL) {
        node_t *next_node = head->next;
        free(head);
        head = next_node;
    }
}

int is_palindrome(const char *str) {
    size_t len = strlen(str);
    if (len == 0) {
        return 1;
    }
    node_t *head = create_node(str[0]);
    if (head == NULL) {
        return 0;
    }
    node_t *tail = head;
    for (size_t i = 1; i < len; i++) {
        node_t *new_node = create_node(str[i]);
        if (new_node == NULL) {
            free_list(head);
            return 0;
        }
        new_node->next = head;
        head = new_node;
    }
    while (head != NULL && tail != NULL) {
        if (head->c != tail->c) {
            free_list(head);
            return 0;
        }
        head = head->next;
        tail = tail->next;
    }
    free_list(head);
    return 1;
}

int main() {
    char str1[] = "racecar";
    char str2[] = "kayak";
    char str3[] = "stressed";
    char str4[] = "level";
    char str5[] = "racecarx";
    char str6[] = "kayaky";
    char str7[] = "stressedx";
    char str8[] = "levelx";
    char str9[] = "";
    char str10[] = "a";
    printf("%s: %d\n", str1, is_palindrome(str1));
    printf("%s: %d\n", str2, is_palindrome(str2));
    printf("%s: %d\n", str3, is_palindrome(str3));
    printf("%s: %d\n", str4, is_palindrome(str4));
    printf("%s: %d\n", str5, is_palindrome(str5));
    printf("%s: %d\n", str6, is_palindrome(str6));
    printf("%s: %d\n", str7, is_palindrome(str7));
    printf("%s: %d\n", str8, is_palindrome(str8));
    printf("%s: %d\n", str9, is_palindrome(str9));
    printf("%s: %d\n", str10, is_palindrome(str10));
    return 0;
}