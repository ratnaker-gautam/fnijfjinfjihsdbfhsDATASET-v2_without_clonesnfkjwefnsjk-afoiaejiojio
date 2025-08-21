//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR_COUNT 256

// Node structure for Huffman tree
typedef struct node {
    int frequency;
    char character;
    struct node *left, *right;
} node;

// Comparison function for sorting nodes by frequency
int compare(const void *a, const void *b) {
    node *node1 = (node *)a;
    node *node2 = (node *)b;
    return node1->frequency - node2->frequency;
}

// Utility function to create a new node
node *create_node(int frequency, char character) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->frequency = frequency;
    new_node->character = character;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// Utility function to create a Huffman tree
node *huffman_tree(int *frequencies, char *characters, int size) {
    // Create a priority queue of nodes
    node **queue = (node **)malloc(size * sizeof(node *));
    int queue_size = 0;

    // Initialize the queue with the leaf nodes
    for (int i = 0; i < size; i++) {
        queue[queue_size++] = create_node(frequencies[i], characters[i]);
    }

    // Build the Huffman tree
    while (queue_size > 1) {
        // Sort the queue by frequency
        qsort(queue, queue_size, sizeof(node *), compare);

        // Create a new node with the combined frequency of the two least frequent nodes
        node *new_node = create_node(queue[0]->frequency + queue[1]->frequency, '\0');

        // Set the left and right children of the new node
        new_node->left = queue[0];
        new_node->right = queue[1];

        // Remove the two least frequent nodes from the queue
        queue_size -= 2;

        // Insert the new node into the queue
        queue[queue_size++] = new_node;
    }

    // Return the root of the Huffman tree
    return queue[0];
}

// Utility function to print the Huffman codes for each character
void print_codes(node *root, int *codes, int code_size) {
    if (root == NULL) {
        return;
    }

    if (root->character != '\0') {
        printf("%c: ", root->character);
        for (int i = 0; i < code_size; i++) {
            printf("%d", codes[i]);
        }
        printf("\n");
        return;
    }

    codes[code_size] = 0;
    print_codes(root->left, codes, code_size + 1);
    codes[code_size] = 1;
    print_codes(root->right, codes, code_size + 1);
}

// Utility function to encode a string using the Huffman codes
char *encode(node *root, char *message) {
    if (root == NULL) {
        return NULL;
    }

    int code_size = 0;
    int *codes = (int *)malloc(strlen(message) * sizeof(int));

    // Get the Huffman codes for each character
    print_codes(root, codes, code_size);

    // Encode the message
    char *encoded_message = (char *)malloc(strlen(message) * code_size * sizeof(char));
    int encoded_message_index = 0;
    for (int i = 0; i < strlen(message); i++) {
        node *current_node = root;
        while (current_node->character != message[i]) {
            if (codes[code_size] == 0) {
                current_node = current_node->left;
            } else {
                current_node = current_node->right;
            }
            code_size++;
        }
        for (int j = code_size - 1; j >= 0; j--) {
            encoded_message[encoded_message_index++] = codes[j] + '0';
        }
    }

    return encoded_message;
}

// Utility function to decode a string using the Huffman codes
char *decode(node *root, char *encoded_message) {
    if (root == NULL) {
        return NULL;
    }

    int encoded_message_index = 0;
    char *decoded_message = (char *)malloc(strlen(encoded_message) * sizeof(char));
    int decoded_message_index = 0;
    node *current_node = root;
    while (encoded_message_index < strlen(encoded_message)) {
        if (encoded_message[encoded_message_index] == '0') {
            current_node = current_node->left;
        } else {
            current_node = current_node->right;
        }
        encoded_message_index++;
        if (current_node->character != '\0') {
            decoded_message[decoded_message_index++] = current_node->character;
            current_node = root;
        }
    }

    return decoded_message;
}

int main() {
    // Define the input string
    char *message = "Huffman Coding";

    // Get the frequencies of each character
    int frequencies[MAX_CHAR_COUNT] = {0};
    for (int i = 0; i < strlen(message); i++) {
        frequencies[(int)message[i]]++;
    }

    // Create the Huffman tree
    node *root = huffman_tree(frequencies, message, strlen(message));

    // Print the Huffman codes for each character
    printf("Huffman Codes:\n");
    print_codes(root, NULL, 0);

    // Encode the message
    char *encoded_message = encode(root, message);

    // Print the encoded message
    printf("Encoded Message: %s\n", encoded_message);

    // Decode the message
    char *decoded_message = decode(root, encoded_message);

    // Print the decoded message
    printf("Decoded Message: %s\n", decoded_message);

    return 0;
}