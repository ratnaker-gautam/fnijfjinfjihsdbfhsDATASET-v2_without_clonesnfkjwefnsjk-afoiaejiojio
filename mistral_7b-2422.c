//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Struct for linked list node
typedef struct Node {
    char data;
    struct Node* next;
} Node;

// Function to create a new node
Node* createNode(char data) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Function to reverse a linked list
Node* reverseList(Node* head) {
    Node* prev = NULL, * curr = head, * next;
    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

// Function to check if a string is palindrome
int isPalindrome(char* str) {
    int len = strlen(str);
    Node* head = NULL, * even = NULL, * odd = NULL;
    int i = 0;

    // Step 1: Build the linked list
    for (; i < len; i++) {
        Node* newNode = createNode(tolower(str[i]));
        if (i <= len/2) {
            if (head == NULL) {
                head = newNode;
                even = head;
            } else {
                even->next = newNode;
                even = even->next;
            }
        } else {
            if (odd == NULL) {
                odd = newNode;
            } else {
                even->next = newNode;
                newNode->next = odd;
                odd = newNode;
            }
        }
    }

    // Step 2: Check if the linked list is palindrome
    Node* temp = reverseList(head);
    for (; odd != NULL && temp != NULL; odd = odd->next, temp = temp->next) {
        if (odd->data != temp->data) {
            freeNode(head);
            return 0;
        }
    }

    freeNode(head);
    return 1;
}

// Function to free a linked list
void freeNode(Node* head) {
    Node* curr = head, * next;
    while (curr != NULL) {
        next = curr->next;
        free(curr);
        curr = next;
    }
}

// Main function
int main() {
    char str[101];

    printf("Enter a string: ");
    scanf("%s", str);

    if (isPalindrome(str)) {
        printf("The given string is a palindrome.\n");
    } else {
        printf("The given string is not a palindrome.\n");
    }

    return 0;
}