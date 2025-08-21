//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_BUCKETS 10
#define MAX_STRING_LENGTH 100

// Structure for a linked list node
struct Node {
    char* data;
    struct Node* next;
};

// Function to create a new node
struct Node* createNode(char* data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = malloc(strlen(data) + 1);
    strcpy(newNode->data, data);
    newNode->next = NULL;
    return newNode;
}

// Function to insert a node into the linked list
void insertNode(struct Node** head, char* data) {
    struct Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
    } else {
        struct Node* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

// Function to print the linked list
void printList(struct Node* head) {
    struct Node* temp = head;
    while (temp != NULL) {
        printf("%s -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// Function to free the linked list
void freeList(struct Node* head) {
    struct Node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp->data);
        free(temp);
    }
}

// Hash function to determine bucket index
int hashFunction(char* str) {
    int index = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        index += str[i];
    }
    return index % NUM_BUCKETS;
}

// Bucket Sort Function
void bucketSort(char* arr[], int n) {
    struct Node** buckets = (struct Node**)malloc(NUM_BUCKETS * sizeof(struct Node*));
    for (int i = 0; i < NUM_BUCKETS; i++) {
        buckets[i] = NULL;
    }

    // Inserting strings into appropriate buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = hashFunction(arr[i]);
        insertNode(&buckets[bucketIndex], arr[i]);
    }

    // Sorting the strings within each bucket
    char* sortedArray[n];
    int index = 0;

    for (int i = 0; i < NUM_BUCKETS; i++) {
        struct Node* current = buckets[i];
        while (current != NULL) {
            sortedArray[index++] = current->data;
            current = current->next;
        }
        freeList(buckets[i]);
    }

    // Copy sorted strings back to original array
    for (int i = 0; i < n; i++) {
        arr[i] = sortedArray[i];
    }

    free(buckets);
}

// Main function
int main() {
    char* arr[] = {
        "banana",
        "apple",
        "orange",
        "grape",
        "pineapple",
        "kiwi",
        "blueberry",
        "avocado",
        "strawberry",
        "watermelon"
    };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array:\n");
    for (int i = 0; i < n; i++) {
        printf("%s ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, n);

    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%s ", arr[i]);
    }
    printf("\n");

    return 0;
}