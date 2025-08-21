//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Claude Shannon
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_CODE_LENGTH 7
#define MAX_CODE_WORDS (1 << (MAX_CODE_LENGTH * 3))
#define CODE_LENGTH_BITS 5
#define CODE_VALUE_BITS (8 - CODE_LENGTH_BITS)
#define CODE_VALUE_MASK ((1 << CODE_VALUE_BITS) - 1)

typedef struct {
    char code[MAX_CODE_LENGTH + 1];
    int value;
} code_word;

int num_code_words = 0;
code_word code_table[MAX_CODE_WORDS];

void init_table() {
    memset(code_table, 0, sizeof(code_table));
    num_code_words = 0;
}

void add_code_word(char* code, int value) {
    if (num_code_words >= MAX_CODE_WORDS) {
        printf("Error: code table is full\n");
        return;
    }

    int code_length = strlen(code);
    if (code_length > MAX_CODE_LENGTH) {
        printf("Error: code is too long\n");
        return;
    }

    code_word cw;
    strcpy(cw.code, code);
    cw.value = value;
    code_table[num_code_words++] = cw;
}

void print_code_table() {
    printf("Code table:\n");
    for (int i = 0; i < num_code_words; i++) {
        printf("%s -> %d\n", code_table[i].code, code_table[i].value);
    }
}

int get_code_value(char* code) {
    for (int i = 0; i < num_code_words; i++) {
        if (strcmp(code_table[i].code, code) == 0) {
            return code_table[i].value;
        }
    }
    return -1;
}

int main() {
    init_table();

    add_code_word("000", 0);
    add_code_word("001", 1);
    add_code_word("010", 2);
    add_code_word("011", 3);
    add_code_word("100", 4);
    add_code_word("101", 5);
    add_code_word("110", 6);
    add_code_word("111", 7);

    print_code_table();

    char input_code[MAX_CODE_LENGTH + 1];
    printf("Enter a code: ");
    scanf("%s", input_code);

    int value = get_code_value(input_code);
    if (value == -1) {
        printf("Invalid code\n");
    } else {
        printf("Code value: %d\n", value);
    }

    return 0;
}