//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_TABLE_SIZE 256
#define MAX_CODE_TABLE_ENTRIES 4096

typedef struct code_table_entry {
    char code;
    int frequency;
} CodeTableEntry;

typedef struct code_table {
    CodeTableEntry entries[MAX_CODE_TABLE_ENTRIES];
    int size;
} CodeTable;

void init_code_table(CodeTable *table) {
    table->size = 0;
    memset(table->entries, 0, sizeof(table->entries));
}

void add_entry(CodeTable *table, char code, int frequency) {
    if (table->size == MAX_CODE_TABLE_ENTRIES) {
        fprintf(stderr, "Code table is full.\n");
        exit(1);
    }

    for (int i = 0; i < table->size; i++) {
        if (table->entries[i].code == code && table->entries[i].frequency == frequency) {
            return;
        }
    }

    CodeTableEntry entry = { code, frequency };
    table->entries[table->size++] = entry;
}

int find_entry(CodeTable *table, char code) {
    for (int i = 0; i < table->size; i++) {
        if (table->entries[i].code == code) {
            return i;
        }
    }

    return -1;
}

int main() {
    FILE *input_file, *output_file;
    char input_filename[100], output_filename[100];
    char buffer[100000];
    CodeTable code_table;

    printf("Enter the input file name: ");
    scanf("%s", input_filename);

    printf("Enter the output file name: ");
    scanf("%s", output_filename);

    input_file = fopen(input_filename, "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error opening input file.\n");
        exit(1);
    }

    output_file = fopen(output_filename, "w");
    if (output_file == NULL) {
        fprintf(stderr, "Error opening output file.\n");
        exit(1);
    }

    init_code_table(&code_table);

    while (fgets(buffer, sizeof(buffer), input_file)!= NULL) {
        int length = strlen(buffer);
        for (int i = 0; i < length; i++) {
            char c = buffer[i];
            int entry_index = find_entry(&code_table, c);
            if (entry_index == -1) {
                add_entry(&code_table, c, 1);
            } else {
                code_table.entries[entry_index].frequency++;
            }
        }
    }

    fprintf(output_file, "Code table:\n");
    for (int i = 0; i < code_table.size; i++) {
        fprintf(output_file, "%c %d\n", code_table.entries[i].code, code_table.entries[i].frequency);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}