//MISTRAL-7B DATASET v1.0 Category: Linked list operations ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <time.h>

#define I2C_ADDR 0x2A
#define BUF_SIZE 10

typedef struct Node {
    char data[BUF_SIZE];
    int len;
    struct Node *next;
} Node;

Node* create_node(const char* data, int len) {
    Node* new_node = (Node*) malloc(sizeof(Node));
    strncpy(new_node->data, data, BUF_SIZE);
    new_node->len = len;
    new_node->next = NULL;
    return new_node;
}

void append(Node** head_ptr, Node* new_node) {
    Node *current;

    if (*head_ptr == NULL) {
        *head_ptr = new_node;
        return;
    }

    current = *head_ptr;
    while (current->next != NULL)
        current = current->next;

    current->next = new_node;
}

void display(Node *node) {
    printf("Data: ");
    if (node != NULL) {
        write(1, node->data, node->len);
        printf(" (Length: %d)\n", node->len);
    } else {
        printf("Empty List\n");
    }
}

Node* read_i2c(int file_desc, Node* head) {
    char buffer[BUF_SIZE];
    int bytes_read;
    Node* new_node;

    while ((bytes_read = read(file_desc, buffer, BUF_SIZE)) > 0) {
        new_node = create_node(buffer, bytes_read);
        append(&head, new_node);
        usleep(100000); // add some delay to simulate i2c communication
    }

    if (bytes_read < 0) {
        perror("Error reading from I2C device");
        return NULL;
    }

    return head;
}

int main() {
    int file;
    Node* head = NULL;
    char buffer[BUF_SIZE];

    if ((file = open("/dev/i2c-1", O_RDWR)) < 0) {
        perror("Failed to open the i2c bus.");
        return 1;
    }

    if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to talk to slave.\n");
        close(file);
        return 1;
    }

    head = read_i2c(file, head);
    display(head);

    close(file);

    while (head != NULL) {
        Node* temp = head;
        head = head->next;
        free(temp->data);
        free(temp);
    }

    return 0;
}