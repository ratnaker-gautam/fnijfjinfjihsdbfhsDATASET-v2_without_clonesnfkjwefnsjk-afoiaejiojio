//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYMBOLS 256 // Number of possible ASCII symbols

typedef struct {
    unsigned char symbol;
    int frequency;
} SymbolFrequency;

typedef struct {
    int count;
    SymbolFrequency symbols[MAX_SYMBOLS];
} FrequencyTable;

void initialize_frequency_table(FrequencyTable* table) {
    table->count = 0;
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        table->symbols[i].symbol = (unsigned char)i;
        table->symbols[i].frequency = 0;
    }
}

void compute_frequency(const char* str, FrequencyTable* table) {
    while (*str) {
        table->symbols[(unsigned char)(*str)].frequency++;
        str++;
    }
    
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        if (table->symbols[i].frequency > 0) {
            table->count++;
        }
    }
}

void sort_frequency_table(FrequencyTable* table) {
    for (int i = 0; i < table->count - 1; i++) {
        for (int j = 0; j < table->count - i - 1; j++) {
            if (table->symbols[j].frequency < table->symbols[j + 1].frequency) {
                SymbolFrequency temp = table->symbols[j];
                table->symbols[j] = table->symbols[j + 1];
                table->symbols[j + 1] = temp;
            }
        }
    }
}

void print_frequency_table(const FrequencyTable* table) {
    printf("Symbol Frequency Table:\n");
    for (int i = 0; i < table->count; i++) {
        printf("Symbol: '%c' | ASCII: %d | Frequency: %d\n", 
               table->symbols[i].symbol, 
               table->symbols[i].symbol, 
               table->symbols[i].frequency);
    }
}

void encode(const char* input, unsigned char* output, int* output_size, FrequencyTable* table) {
    int input_len = strlen(input);
    *output_size = 0;

    for (int i = 0; i < input_len; i++) {
        unsigned char symbol = (unsigned char)input[i];
        int code_len = (int)(table->symbols[symbol].frequency / table->count * 8);
        
        // Simple run-length encoding example
        int count = 1;
        while (i < input_len - 1 && input[i] == input[i + 1]) {
            count++;
            i++;
        }
        output[(*output_size)++] = (unsigned char)count;
        output[(*output_size)++] = symbol;
    }
}

void decode(const unsigned char* input, int input_size, char* output, int* output_size) {
    *output_size = 0;
    
    for (int i = 0; i < input_size; i += 2) {
        int count = (int)input[i];
        unsigned char symbol = input[i + 1];
        
        for (int j = 0; j < count; j++) {
            output[(*output_size)++] = symbol;
        }
    }
    output[*output_size] = '\0'; // Null-terminate decoded string
}

int main() {
    const char* text = "aaabbbccccdde";
    FrequencyTable frequency_table;
    initialize_frequency_table(&frequency_table);

    compute_frequency(text, &frequency_table);
    sort_frequency_table(&frequency_table);
    print_frequency_table(&frequency_table);

    unsigned char encoded[256];
    int encoded_size = 0;
    encode(text, encoded, &encoded_size, &frequency_table);
    
    printf("\nEncoded Output:\n");
    for (int i = 0; i < encoded_size; i++) {
        printf("%d ", encoded[i]);
    }
    printf("\n");

    char decoded[256];
    int decoded_size = 0;
    decode(encoded, encoded_size, decoded, &decoded_size);

    printf("\nDecoded Output: %s\n", decoded);

    return 0;
}