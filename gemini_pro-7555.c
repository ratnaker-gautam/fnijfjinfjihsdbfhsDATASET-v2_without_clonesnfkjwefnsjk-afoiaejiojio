//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>

// A Huffman tree node
typedef struct HuffmanNode
{
    int data;
    unsigned freq;
    struct HuffmanNode *left, *right;
} HuffmanNode;

// A Min Heap: Collection of Huffman Nodes
typedef struct MinHeap
{
    unsigned size;    // Current size of min heap
    unsigned capacity; // Max size of min heap
    HuffmanNode **arr; // Array of min heap node pointers
} MinHeap;

// A utility function to create a min heap
MinHeap *createMinHeap(unsigned capacity)
{
    MinHeap *minHeap = (MinHeap *)malloc(sizeof(MinHeap));
    minHeap->size = 0;
    minHeap->capacity = capacity;
    minHeap->arr = (HuffmanNode **)malloc(minHeap->capacity * sizeof(HuffmanNode *));
    return minHeap;
}

// A utility function to swap two Huffman nodes in a min heap
void swapHuffmanNodes(HuffmanNode **a, HuffmanNode **b)
{
    HuffmanNode *temp = *a;
    *a = *b;
    *b = temp;
}

// The standard min heapify function
void minHeapify(MinHeap *minHeap, int idx)
{
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < minHeap->size && minHeap->arr[left]->freq < minHeap->arr[smallest]->freq)
        smallest = left;

    if (right < minHeap->size && minHeap->arr[right]->freq < minHeap->arr[smallest]->freq)
        smallest = right;

    if (smallest != idx)
    {
        swapHuffmanNodes(&minHeap->arr[smallest], &minHeap->arr[idx]);
        minHeapify(minHeap, smallest);
    }
}

// A utility function to check if this node is a leaf
int isLeaf(HuffmanNode *root)
{
    return !(root->left) && !(root->right);
}

// A utility function to create a new Huffman node
HuffmanNode *createHuffmanNode(int data, unsigned freq)
{
    HuffmanNode *node = (HuffmanNode *)malloc(sizeof(HuffmanNode));
    node->data = data;
    node->freq = freq;
    node->left = node->right = NULL;
    return node;
}

// A utility function to insert a Huffman node to the min heap
void insertHuffmanNode(MinHeap *minHeap, HuffmanNode *node)
{
    minHeap->arr[minHeap->size++] = node;
    int i = minHeap->size - 1;

    while (i && node->freq < minHeap->arr[(i - 1) / 2]->freq)
    {
        minHeap->arr[i] = minHeap->arr[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    minHeap->arr[i] = node;
}

// A standard function to build a min heap
void buildMinHeap(MinHeap *minHeap)
{
    int n = minHeap->size - 1;
    int i;
    for (i = (n - 1) / 2; i >= 0; i--)
        minHeapify(minHeap, i);
}

// A utility function to print an array of size n
void printArr(int arr[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        printf("%d", arr[i]);
    printf("\n");
}

// Utility function to check if Huffman Tree contains only a single node
int isSingleton(HuffmanNode *root)
{
    return !root->left && !root->right;
}

// The main function that builds a Huffman Tree and print its code
// print the codes by traversing the tree
void printCodes(HuffmanNode *root, int arr[], int top)
{
    // Assign 0 to left edge and recur
    if (root->left)
    {
        arr[top] = 0;
        printCodes(root->left, arr, top + 1);
    }

    // Assign 1 to right edge and recur
    if (root->right)
    {
        arr[top] = 1;
        printCodes(root->right, arr, top + 1);
    }

    // If this is a leaf node, then it contains one of the input
    // characters, print the character and its code
    if (isLeaf(root))
    {
        printf("%c: ", root->data);
        printArr(arr, top);
    }
}

// The main function that builds a Huffman Tree and print its code
// This function allocates a new Huffman tree and populates it
// from the given characters and their frequencies
HuffmanNode *buildHuffmanTree(int data[], int freq[], int size)
{
    HuffmanNode *left, *right, *top;

    // Create a min heap of capacity equal to size.
    // Initially, the min heap will be empty.
    MinHeap *minHeap = createMinHeap(size);

    // Insert Huffman nodes into the min heap
    for (int i = 0; i < size; i++)
        insertHuffmanNode(minHeap, createHuffmanNode(data[i], freq[i]));

    // Build the Huffman tree by extracting
    // two nodes from the min heap repeatedly
    while (minHeap->size != 1)
    {
        // Extract the two minimum
        // freq items from min heap
        left = minHeap->arr[0];
        minHeap->size -= 1;
        minHeapify(minHeap, 0);
        right = minHeap->arr[0];
        minHeap->size -= 1;
        minHeapify(minHeap, 0);

        // Create a new internal node with
        // frequency equal to the sum of the
        // two nodes' frequencies. Make the
        // first extracted node as its left child
        // and the other extracted node as its right child
        top = createHuffmanNode(0, left->freq + right->freq);
        top->left = left;
        top->right = right;

        // Insert the new node to the min heap
        insertHuffmanNode(minHeap, top);
    }

    // The remaining node is the root node
    // and the tree is complete
    return minHeap->arr[0];
}

// A utility function to check if the given array of
// frequencies can be encoded using Huffman codes
int canBeEncoded(int freq[], int n)
{
    // There must be at least two characters
    if (n < 2)
        return 0;

    // Huffman codes can be constructed only when
    // there are more than one character with a
    // non-zero frequency
    int sum = 0;
    for (int i = 0; i < n; i++)
        sum += freq[i];
    return sum > 0;
}

// The main function that Huffman Codes the given data
// and returns the encoded result
void huffmanCodes(int data[], int freq[], int size)
{
    // Check if the array of frequencies
    // can be encoded
    if (canBeEncoded(freq, size))
    {
        // Construct a Huffman Tree from input
        // characters and frequencies
        HuffmanNode *root = buildHuffmanTree(data, freq, size);

        // Print Huffman codes using the Huffman tree
        int arr[100]; // An array of size 100 is created to store codes
        printCodes(root, arr, 0);
    }
    else
    {
        printf("The given input cannot be encoded using Huffman codes");
    }
}

// Driver function to test the above code
int main()
{
    char data[] = {'a', 'b', 'c', 'd', 'e', 'f'};
    int freq[] = {5, 9, 12, 13, 16, 45};
    int size = sizeof(data) / sizeof(data[0]);

    printf("Char    Frequency    Huffman Code\n");
    printf("-----------------------------------\n");
    huffmanCodes(data, freq, size);

    return 0;
}