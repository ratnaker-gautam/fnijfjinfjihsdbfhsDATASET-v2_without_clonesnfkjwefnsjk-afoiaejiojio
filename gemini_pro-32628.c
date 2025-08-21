//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A structure to hold the intrusion detection data
typedef struct {
    char *ip_address;
    int port;
    char *signature;
    char *timestamp;
} intrusion_detection_data;

// A linked list to hold the intrusion detection data
typedef struct intrusion_detection_node {
    intrusion_detection_data data;
    struct intrusion_detection_node *next;
} intrusion_detection_node;

// A function to create a new intrusion detection node
intrusion_detection_node *new_intrusion_detection_node(char *ip_address, int port, char *signature, char *timestamp) {
    intrusion_detection_node *node = malloc(sizeof(intrusion_detection_node));
    if (node == NULL) {
        return NULL;
    }
    node->data.ip_address = strdup(ip_address);
    node->data.port = port;
    node->data.signature = strdup(signature);
    node->data.timestamp = strdup(timestamp);
    node->next = NULL;
    return node;
}

// A function to add a new intrusion detection node to the linked list
void add_intrusion_detection_node(intrusion_detection_node **head, intrusion_detection_node *node) {
    if (*head == NULL) {
        *head = node;
    } else {
        intrusion_detection_node *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = node;
    }
}

// A function to print the intrusion detection data
void print_intrusion_detection_data(intrusion_detection_data data) {
    printf("IP Address: %s\n", data.ip_address);
    printf("Port: %d\n", data.port);
    printf("Signature: %s\n", data.signature);
    printf("Timestamp: %s\n", data.timestamp);
}

// A function to free the memory allocated for the intrusion detection node
void free_intrusion_detection_node(intrusion_detection_node *node) {
    free(node->data.ip_address);
    free(node->data.signature);
    free(node->data.timestamp);
    free(node);
}

// A function to free the memory allocated for the linked list
void free_intrusion_detection_list(intrusion_detection_node *head) {
    intrusion_detection_node *current = head;
    while (current != NULL) {
        intrusion_detection_node *next = current->next;
        free_intrusion_detection_node(current);
        current = next;
    }
}

// The main function
int main() {
    // Create a new linked list to hold the intrusion detection data
    intrusion_detection_node *head = NULL;

    // Add some intrusion detection data to the linked list
    add_intrusion_detection_node(&head, new_intrusion_detection_node("192.168.1.1", 80, "SQL injection", "2023-01-01 00:00:00"));
    add_intrusion_detection_node(&head, new_intrusion_detection_node("192.168.1.2", 443, "Cross-site scripting", "2023-01-02 00:00:00"));
    add_intrusion_detection_node(&head, new_intrusion_detection_node("192.168.1.3", 22, "SSH brute force", "2023-01-03 00:00:00"));

    // Print the intrusion detection data
    intrusion_detection_node *current = head;
    while (current != NULL) {
        print_intrusion_detection_data(current->data);
        current = current->next;
    }

    // Free the memory allocated for the linked list
    free_intrusion_detection_list(head);

    return 0;
}