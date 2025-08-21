//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node
{
    int freq;
    char data;
    struct node *left;
    struct node *right;
} node;

node *new_node(char data, int freq)
{
    node *new = (node *)malloc(sizeof(node));
    new->data = data;
    new->freq = freq;
    new->left = NULL;
    new->right = NULL;
    return new;
}

void print_inorder(node *root)
{
    if (root == NULL)
        return;
    print_inorder(root->left);
    printf("%c: %d\n", root->data, root->freq);
    print_inorder(root->right);
}

void build_heap(node *arr[], int n)
{
    int i;
    for (i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);
}

void heapify(node *arr[], int n, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < n && arr[left]->freq > arr[largest]->freq)
        largest = left;
    if (right < n && arr[right]->freq > arr[largest]->freq)
        largest = right;
    if (largest != i)
    {
        node *temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;
        heapify(arr, n, largest);
    }
}

node *extract_min(node *arr[], int *n)
{
    if (*n == 0)
        return NULL;
    node *min = arr[0];
    arr[0] = arr[*n - 1];
    (*n)--;
    heapify(arr, *n, 0);
    return min;
}

node *insert_node(node *arr[], int *n, node *new)
{
    (*n)++;
    arr[*n - 1] = new;
    build_heap(arr, *n);
}

node *build_huffman_tree(char data[], int freq[], int size)
{
    node *arr[size];
    int i;
    for (i = 0; i < size; i++)
        arr[i] = new_node(data[i], freq[i]);
    int n = size;
    while (n > 1)
    {
        node *left = extract_min(arr, &n);
        node *right = extract_min(arr, &n);
        node *new = new_node('\0', left->freq + right->freq);
        new->left = left;
        new->right = right;
        insert_node(arr, &n, new);
    }
    return extract_min(arr, &n);
}

void print_codes(node *root, char code[], int top)
{
    if (root == NULL)
        return;
    if (root->data != '\0')
    {
        printf("%c: %s\n", root->data, code);
        return;
    }
    code[top] = '0';
    print_codes(root->left, code, top + 1);
    code[top] = '1';
    print_codes(root->right, code, top + 1);
}

void encode_string(node *root, char *str, char *encoded)
{
    int top = 0;
    while (*str != '\0')
    {
        node *curr = root;
        while (curr->data != *str)
        {
            if (*str == curr->left->data)
                encoded[top++] = '0';
            else
                encoded[top++] = '1';
            curr = *str == curr->left->data ? curr->left : curr->right;
        }
        str++;
    }
    encoded[top] = '\0';
}

int main()
{
    char data[] = {'a', 'b', 'c', 'd', 'e', 'f'};
    int freq[] = {5, 9, 12, 13, 16, 45};
    int size = sizeof(data) / sizeof(data[0]);
    node *root = build_huffman_tree(data, freq, size);
    print_inorder(root);
    char code[size];
    print_codes(root, code, 0);
    char str[] = "abcaba";
    char encoded[100];
    encode_string(root, str, encoded);
    printf("Encoded string: %s", encoded);
    return 0;
}