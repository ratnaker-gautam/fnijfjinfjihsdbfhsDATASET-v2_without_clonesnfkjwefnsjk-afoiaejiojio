//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define MAX_TOKENS 50

typedef struct {
    char *tokens[MAX_TOKENS];
    int tokenCount;
} SyntaxTree;

void initializeTree(SyntaxTree *tree) {
    tree->tokenCount = 0;
    for (int i = 0; i < MAX_TOKENS; i++) {
        tree->tokens[i] = NULL;
    }
}

void freeTree(SyntaxTree *tree) {
    for (int i = 0; i < tree->tokenCount; i++) {
        free(tree->tokens[i]);
    }
}

void parseLine(const char *line, SyntaxTree *tree) {
    char *token = strtok(strdup(line), " \n");
    while (token != NULL && tree->tokenCount < MAX_TOKENS) {
        tree->tokens[tree->tokenCount++] = strdup(token);
        token = strtok(NULL, " \n");
    }
}

void printSyntaxTree(const SyntaxTree *tree) {
    printf("Parsed Tokens:\n");
    for (int i = 0; i < tree->tokenCount; i++) {
        printf("  Token[%d]: %s\n", i, tree->tokens[i]);
    }
}

void shockReaction(const char *message) {
    printf("💥 SHOCKED! 💥 %s\n", message);
}

void parseCodeFromFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        shockReaction("Could not open file!");
        return;
    }
    
    SyntaxTree tree;
    initializeTree(&tree);
    char line[MAX_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        if (line[0] != '\n') { // Ignore empty lines
            parseLine(line, &tree);
        }
    }

    fclose(file);
    printSyntaxTree(&tree);
    freeTree(&tree);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        shockReaction("No filename provided!");
        return 1;
    }

    printf("🔍 Starting parse of the file: %s\n", argv[1]);
    parseCodeFromFile(argv[1]);
    printf("✅ Parsing complete! Thanks for using the parser!\n");
    
    return 0;
}