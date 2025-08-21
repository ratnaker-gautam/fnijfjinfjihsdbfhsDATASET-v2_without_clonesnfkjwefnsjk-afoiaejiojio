//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 256
#define MAX_CODE_LEN 15

typedef struct {
    int frequency;
    char ch;
    struct node* left;
    struct node* right;
} node;

typedef struct {
    node* root;
    char* output;
} huffman_tree;

int compare_nodes(const void* a, const void* b) {
    node* na = *(node**)a;
    node* nb = *(node**)b;

    if (na->frequency == nb->frequency) {
        return strcmp(na->ch, nb->ch);
    } else {
        return na->frequency - nb->frequency;
    }
}

void build_huffman_tree(huffman_tree* ht) {
    int num_chars = strlen(ht->output);
    int* char_frequencies = (int*)malloc(sizeof(int) * num_chars);
    memset(char_frequencies, 0, sizeof(int) * num_chars);

    for (int i = 0; i < num_chars; i++) {
        char_frequencies[i] = 0;
        for (int j = 0; j < strlen(ht->output); j++) {
            if (ht->output[j] == 'a'+i) {
                char_frequencies[i]++;
            }
        }
    }

    qsort(char_frequencies, num_chars, sizeof(int), compare_nodes);

    ht->root = (node*)malloc(sizeof(node) * num_chars);
    int left_index = 0;
    int right_index = 0;

    for (int i = 0; i < num_chars; i++) {
        ht->root[i].frequency = char_frequencies[i];
        ht->root[i].ch = 'a'+i;
        ht->root[i].left = NULL;
        ht->root[i].right = NULL;

        if (left_index < right_index) {
            ht->root[i].left = &ht->root[char_frequencies[left_index++]];
        } else {
            ht->root[i].right = &ht->root[char_frequencies[right_index++]];
        }
    }
}

void print_huffman_tree(huffman_tree* ht) {
    printf("Huffman Tree:\n");

    for (int i = 0; i < strlen(ht->output); i++) {
        printf("%c : %d\n", ht->output[i], ht->root[i].frequency);
    }
}

void compress_data(huffman_tree* ht, FILE* input, FILE* output) {
    char c;
    int index = 0;

    while ((c = fgetc(input))!= EOF) {
        node* current = ht->root;

        while (current!= NULL && current->ch!= c) {
            if (current->left!= NULL) {
                current = current->left;
            } else {
                current = current->right;
            }
        }

        if (current == NULL) {
            fprintf(stderr, "Invalid character encountered while compressing.\n");
            exit(1);
        }

        if (current->frequency > 0) {
            fputc(current->ch, output);
            current->frequency--;
        }

        index++;
    }

    fclose(input);
    fclose(output);
}

int main() {
    char* input_file = "input.txt";
    char* output_file = "output.txt";

    FILE* input = fopen(input_file, "r");
    FILE* output = fopen(output_file, "w");

    huffman_tree ht;
    ht.output = (char*)malloc(sizeof(char) * strlen(input_file));
    strcpy(ht.output, input_file);

    build_huffman_tree(&ht);
    print_huffman_tree(&ht);

    compress_data(&ht, input, output);

    fclose(input);
    fclose(output);

    return 0;
}