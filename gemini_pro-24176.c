//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYMBOLS 256

typedef struct {
  unsigned char symbol;
  unsigned int frequency;
} Symbol;

typedef struct {
  unsigned char symbol;
  char *code;
} Code;

Symbol symbols[MAX_SYMBOLS];
Code codes[MAX_SYMBOLS];
unsigned int symbol_count;
unsigned int code_count;

void sort_symbols() {
  for (unsigned int i = 0; i < symbol_count - 1; i++) {
    for (unsigned int j = i + 1; j < symbol_count; j++) {
      if (symbols[i].frequency > symbols[j].frequency) {
        Symbol temp = symbols[i];
        symbols[i] = symbols[j];
        symbols[j] = temp;
      }
    }
  }
}

void build_tree(unsigned int left, unsigned int right) {
  if (left == right) {
    return;
  }

  unsigned int mid = (left + right) / 2;

  build_tree(left, mid);
  build_tree(mid + 1, right);

  unsigned int frequency = symbols[mid].frequency + symbols[mid + 1].frequency;
  symbols[mid].frequency = frequency;
  symbols[mid + 1].frequency = 0;

  for (unsigned int i = mid + 2; i <= right; i++) {
    if (symbols[i].frequency > 0) {
      symbols[mid + 1] = symbols[i];
      symbols[i].frequency = 0;
      break;
    }
  }

  codes[mid].code = malloc(code_count + 1);
  strcpy(codes[mid].code, codes[mid + 1].code);
  strcat(codes[mid].code, "0");

  codes[mid + 1].code = malloc(code_count + 1);
  strcpy(codes[mid + 1].code, codes[mid].code);
  strcat(codes[mid + 1].code, "1");

  code_count++;
}

void encode(const char *input, char *output) {
  unsigned int input_length = strlen(input);
  unsigned int output_length = input_length * 8;

  for (unsigned int i = 0; i < input_length; i++) {
    unsigned char symbol = input[i];
    unsigned int index;

    for (index = 0; index < symbol_count; index++) {
      if (symbols[index].symbol == symbol) {
        break;
      }
    }

    strcat(output, codes[index].code);
  }

  output[output_length] = '\0';
}

void decode(const char *input, char *output) {
  unsigned int input_length = strlen(input);
  unsigned int output_length = input_length / 8;

  unsigned int index = 0;
  unsigned int symbol_index = 0;

  while (index < input_length) {
    unsigned char bit = input[index] - '0';

    if (bit == 0) {
      symbol_index = symbol_index * 2;
    } else {
      symbol_index = symbol_index * 2 + 1;
    }

    index++;

    while (symbols[symbol_index].frequency == 0) {
      symbol_index = symbol_index / 2;
    }

    output[index - 1] = symbols[symbol_index].symbol;
  }

  output[output_length] = '\0';
}

int main() {
  char input[] = "Hello, world!";
  char output[1024];

  // Count the frequency of each symbol.
  for (unsigned int i = 0; i < strlen(input); i++) {
    unsigned char symbol = input[i];
    unsigned int index;

    for (index = 0; index < symbol_count; index++) {
      if (symbols[index].symbol == symbol) {
        break;
      }
    }

    if (index == symbol_count) {
      symbols[symbol_count].symbol = symbol;
      symbols[symbol_count].frequency = 0;
      symbol_count++;
    }

    symbols[index].frequency++;
  }

  // Sort the symbols by frequency.
  sort_symbols();

  // Build the Huffman tree.
  build_tree(0, symbol_count - 1);

  // Encode the input string.
  encode(input, output);

  // Decode the output string.
  decode(output, input);

  // Print the encoded and decoded strings.
  printf("Encoded: %s\n", output);
  printf("Decoded: %s\n", input);

  return 0;
}