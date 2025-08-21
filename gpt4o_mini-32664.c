//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ITEMS 100
#define MAX_ITEM_LENGTH 50

typedef struct {
    char item[MAX_ITEM_LENGTH];
    int count;
} ItemCount;

void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int find_item(ItemCount *item_counts, int num_items, const char *item) {
    for (int i = 0; i < num_items; i++) {
        if (strcmp(item_counts[i].item, item) == 0) {
            return i;
        }
    }
    return -1;
}

void increment_item_count(ItemCount *item_counts, int *num_items, const char *item) {
    int index = find_item(item_counts, *num_items, item);
    if (index >= 0) {
        item_counts[index].count++;
    } else {
        strcpy(item_counts[*num_items].item, item);
        item_counts[*num_items].count = 1;
        (*num_items)++;
    }
}

void read_data(const char *filename, ItemCount *item_counts, int *num_items) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        trim_newline(line);
        increment_item_count(item_counts, num_items, line);
    }
    
    fclose(file);
}

void write_data(const char *filename, ItemCount *item_counts, int num_items) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < num_items; i++) {
        fprintf(file, "%s: %d\n", item_counts[i].item, item_counts[i].count);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file.csv> <output_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    ItemCount item_counts[MAX_ITEMS];
    int num_items = 0;

    read_data(argv[1], item_counts, &num_items);
    write_data(argv[2], item_counts, num_items);

    printf("Data mining completed. Results written to %s\n", argv[2]);

    return EXIT_SUCCESS;
}