//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: artistic
// A vibrant tapestry of Huffman-esque artistry

#include <assert.h>
#include <stdlib.h>

// A symbolic palette of frequency
typedef struct {
    char symbol;
    int  frequency;
} PaletteEntry;

// A nimble conductor of Huffman nodes
typedef struct HuffmanNode {
    PaletteEntry entry;
    struct HuffmanNode *left;
    struct HuffmanNode *right;
} HuffmanNode;

// A trellis guiding the Huffman code
typedef struct HuffmanCode {
    char *code;
    int  length;
} HuffmanCode;

// An ode to the Huffman tree
HuffmanNode *buildHuffmanTree(PaletteEntry *palette, int size) {
    assert(size > 0);

    // A symphony of nodes, each a brushstroke
    HuffmanNode **nodes = malloc(size * sizeof(HuffmanNode *));
    for (int i = 0; i < size; i++) {
        nodes[i] = malloc(sizeof(HuffmanNode));
        nodes[i]->entry = palette[i];
        nodes[i]->left = NULL;
        nodes[i]->right = NULL;
    }

    // A graceful dance of merges
    while (size > 1) {
        // A waltz of frequencies, finding the least frequent pair
        int min1 = 0, min2 = 1;
        for (int i = 2; i < size; i++) {
            if (nodes[i]->entry.frequency < nodes[min1]->entry.frequency) {
                min2 = min1;
                min1 = i;
            } else if (nodes[i]->entry.frequency < nodes[min2]->entry.frequency) {
                min2 = i;
            }
        }

        // A new node, a harmony of the two least frequent
        HuffmanNode *newNode = malloc(sizeof(HuffmanNode));
        newNode->entry.frequency = nodes[min1]->entry.frequency + nodes[min2]->entry.frequency;
        newNode->left = nodes[min1];
        newNode->right = nodes[min2];

        // A farewell to the merged nodes, their work now complete
        free(nodes[min1]);
        free(nodes[min2]);

        // A shift in the spotlight, the new node takes its place
        nodes[size - 2] = newNode;
        size--;
    }

    // The root of the Huffman tree, a masterpiece of compression
    return nodes[0];
}

// A traversal of the Huffman tree, weaving codes
void assignHuffmanCodes(HuffmanNode *root, HuffmanCode *codes, char *prefix, int prefixLength) {
    if (root->left == NULL && root->right == NULL) {
        // A leaf, a single brushstroke
        codes[root->entry.symbol - 'a'].code = malloc(prefixLength + 1);
        strcpy(codes[root->entry.symbol - 'a'].code, prefix);
        codes[root->entry.symbol - 'a'].length = prefixLength;
    } else {
        // A branch, a fork in the path
        char newPrefix[prefixLength + 1];
        strcpy(newPrefix, prefix);
        newPrefix[prefixLength] = '0';
        assignHuffmanCodes(root->left, codes, newPrefix, prefixLength + 1);
        newPrefix[prefixLength] = '1';
        assignHuffmanCodes(root->right, codes, newPrefix, prefixLength + 1);
    }
}

// A tapestry unveiled, the encoded message
char *encodeMessage(char *message, HuffmanCode *codes) {
    int messageLength = strlen(message);
    int encodedLength = 0;

    // A calculation of the canvas size
    for (int i = 0; i < messageLength; i++) {
        encodedLength += codes[message[i] - 'a'].length;
    }

    char *encodedMessage = malloc(encodedLength + 1);
    int encodedIndex = 0;

    // A dance of brushstrokes, the message takes form
    for (int i = 0; i < messageLength; i++) {
        strcpy(encodedMessage + encodedIndex, codes[message[i] - 'a'].code);
        encodedIndex += codes[message[i] - 'a'].length;
    }

    encodedMessage[encodedLength] = '\0';
    return encodedMessage;
}

// A maestro of decompression, revealing the hidden message
char *decodeMessage(char *encodedMessage, HuffmanNode *root) {
    HuffmanNode *currentNode = root;
    int decodedLength = strlen(encodedMessage);
    char *decodedMessage = malloc(decodedLength + 1);
    int decodedIndex = 0;

    // A journey through the tree, guided by the encoded bits
    for (int i = 0; i < decodedLength; i++) {
        if (encodedMessage[i] == '0') {
            currentNode = currentNode->left;
        } else {
            currentNode = currentNode->right;
        }

        if (currentNode->left == NULL && currentNode->right == NULL) {
            // A leaf, a stroke of inspiration revealed
            decodedMessage[decodedIndex++] = currentNode->entry.symbol;
            currentNode = root;
        }
    }

    decodedMessage[decodedIndex] = '\0';
    return decodedMessage;
}

// A sonnet of characters, their frequencies in a palette
int main() {
    PaletteEntry palette[] = {
        {'a', 5},
        {'b', 9},
        {'c', 12},
        {'d', 13},
        {'e', 16},
        {'f', 4},
        {'g', 10},
        {'h', 2},
        {'i', 6},
        {'j', 1},
        {'k', 7},
        {'l', 8},
        {'m', 11},
        {'n', 14},
        {'o', 15},
        {'p', 3},
        {'q', 1},
        {'r', 8},
        {'s', 11},
        {'t', 9},
        {'u', 6},
        {'v', 5},
        {'w', 3},
        {'x', 2},
        {'y', 1},
        {'z', 1},
    };

    // A canvas prepared, ready to bear the encoded message
    HuffmanCode codes[26];
    for (int i = 0; i < 26; i++) {
        codes[i].code = NULL;
        codes[i].length = 0;
    }

    // The genesis of the Huffman tree, a masterpiece of symbol organization
    HuffmanNode *root = buildHuffmanTree(palette, 26);

    // A brush dance in the tree, weaving a tapestry of Huffman codes
    assignHuffmanCodes(root, codes, "", 0);

    // A message whispered to the wind, carried by the encoded bits
    char *encodedMessage = encodeMessage("abracadabra", codes);
    printf("Encoded Message: %s\n", encodedMessage);

    // A whisper reborn, the message unveiled from its coded form
    char *decodedMessage = decodeMessage(encodedMessage, root);
    printf("Decoded Message: %s\n", decodedMessage);

    // A farewell to the brushes, their artistry now complete
    free(encodedMessage);
    free(decodedMessage);
    free(root);
    for (int i = 0; i < 26; i++) {
        if (codes[i].code != NULL) {
            free(codes[i].code);
        }
    }
    return 0;
}