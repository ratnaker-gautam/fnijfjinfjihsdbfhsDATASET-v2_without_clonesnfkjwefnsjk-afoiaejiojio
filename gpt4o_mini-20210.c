//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYMBOLS 256

typedef struct {
    unsigned char symbol;
    int frequency;
} FrequencyNode;

typedef struct {
    FrequencyNode *nodes;
    int size;
    int capacity;
} FrequencyTable;

void initFrequencyTable(FrequencyTable *table) {
    table->size = 0;
    table->capacity = MAX_SYMBOLS;
    table->nodes = (FrequencyNode *)malloc(table->capacity * sizeof(FrequencyNode));
    if (!table->nodes) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
}

void addSymbol(FrequencyTable *table, unsigned char symbol) {
    for (int i = 0; i < table->size; i++) {
        if (table->nodes[i].symbol == symbol) {
            table->nodes[i].frequency++;
            return;
        }
    }

    if (table->size >= table->capacity) {
        table->capacity *= 2;
        table->nodes = (FrequencyNode *)realloc(table->nodes, table->capacity * sizeof(FrequencyNode));
        if (!table->nodes) {
            fprintf(stderr, "Memory reallocation failed!\n");
            exit(EXIT_FAILURE);
        }
    }

    table->nodes[table->size].symbol = symbol;
    table->nodes[table->size].frequency = 1;
    table->size++;
}

int compareFrequency(const void *a, const void *b) {
    return ((FrequencyNode *)b)->frequency - ((FrequencyNode *)a)->frequency;
}

void buildFrequencyTable(const char *input, FrequencyTable *table) {
    for (size_t i = 0; i < strlen(input); i++) {
        addSymbol(table, input[i]);
    }
    qsort(table->nodes, table->size, sizeof(FrequencyNode), compareFrequency);
}

void printFrequencyTable(const FrequencyTable *table) {
    printf("Symbol Frequency Table:\n");
    for (int i = 0; i < table->size; i++) {
        printf("'%c' : %d\n", table->nodes[i].symbol, table->nodes[i].frequency);
    }
}

void compressData(const char *input, const FrequencyTable *table) {
    printf("\nCompressed Data (using frequencies):\n");
    for (size_t i = 0; i < strlen(input); i++) {
        for (int j = 0; j < table->size; j++) {
            if (input[i] == table->nodes[j].symbol) {
                printf("%d ", table->nodes[j].frequency);
                break;
            }
        }
    }
    printf("\n");
}

void freeFrequencyTable(FrequencyTable *table) {
    free(table->nodes);
}

int main() {
    const char *text = "hello world! this is a simple compression example.";
    FrequencyTable table;

    initFrequencyTable(&table);
    buildFrequencyTable(text, &table);
    printFrequencyTable(&table);
    compressData(text, &table);
    freeFrequencyTable(&table);

    return 0;
}