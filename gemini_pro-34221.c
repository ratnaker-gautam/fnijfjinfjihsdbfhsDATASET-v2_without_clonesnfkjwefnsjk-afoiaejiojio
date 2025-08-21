//GEMINI-pro DATASET v1.0 Category: Huffman Coding Implementation ; Style: surrealist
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

int compareSymbols(const void *a, const void *b) {
  const Symbol *sa = (const Symbol *)a;
  const Symbol *sb = (const Symbol *)b;
  return sa->frequency - sb->frequency;
}

void buildTree(Symbol *symbols, unsigned int numSymbols, Code *codes) {
  while (numSymbols > 1) {
    // Find the two symbols with the lowest frequencies
    int min1 = 0;
    int min2 = 1;
    for (unsigned int i = 2; i < numSymbols; i++) {
      if (symbols[i].frequency < symbols[min1].frequency) {
        min2 = min1;
        min1 = i;
      } else if (symbols[i].frequency < symbols[min2].frequency) {
        min2 = i;
      }
    }

    // Create a new symbol with the combined frequency of the two symbols
    Symbol newSymbol;
    newSymbol.symbol = numSymbols;
    newSymbol.frequency = symbols[min1].frequency + symbols[min2].frequency;

    // Create a new code for the new symbol
    Code newCode;
    newCode.symbol = numSymbols;
    newCode.code = malloc(strlen(codes[min1].code) + strlen(codes[min2].code) + 1);
    strcpy(newCode.code, codes[min1].code);
    strcat(newCode.code, codes[min2].code);

    // Replace the two symbols with the new symbol
    symbols[min1] = newSymbol;
    symbols[min2] = symbols[numSymbols - 1];
    codes[numSymbols] = newCode;

    numSymbols--;
  }
}

void printCodes(Code *codes, unsigned int numSymbols) {
  for (unsigned int i = 0; i < numSymbols; i++) {
    printf("%c: %s\n", codes[i].symbol, codes[i].code);
  }
}

int main() {
  // Get the input string
  char *input = "The quick brown fox jumps over the lazy dog";

  // Count the frequency of each symbol
  unsigned int symbolFrequencies[MAX_SYMBOLS] = {0};
  for (unsigned int i = 0; i < strlen(input); i++) {
    symbolFrequencies[input[i]]++;
  }

  // Create an array of symbols
  Symbol symbols[MAX_SYMBOLS];
  unsigned int numSymbols = 0;
  for (unsigned int i = 0; i < MAX_SYMBOLS; i++) {
    if (symbolFrequencies[i] > 0) {
      symbols[numSymbols].symbol = i;
      symbols[numSymbols].frequency = symbolFrequencies[i];
      numSymbols++;
    }
  }

  // Sort the symbols by frequency
  qsort(symbols, numSymbols, sizeof(Symbol), compareSymbols);

  // Build the Huffman tree
  Code codes[MAX_SYMBOLS];
  buildTree(symbols, numSymbols, codes);

  // Print the Huffman codes
  printCodes(codes, numSymbols);

  return 0;
}