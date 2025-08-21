//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_TOKENS 100

typedef struct {
    char *text;
    int probability;
} Fortune;

typedef struct {
    char *text;
    int value;
} Token;

Fortune fortunes[MAX_FORTUNES];
Token tokens[MAX_TOKENS];

int numFortunes = 0;
int numTokens = 0;

void loadFortunes() {
    FILE *fp;
    char line[256];
    int i = 0;
    
    fp = fopen("fortunes.txt", "r");
    if (fp == NULL) {
        printf("Error opening fortunes file.\n");
        exit(1);
    }
    
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (i >= MAX_FORTUNES) {
            printf("Error: Too many fortunes.\n");
            exit(1);
        }
        fortunes[i].text = strdup(line);
        fortunes[i].probability = rand() % 100;
        i++;
    }
    
    fclose(fp);
}

void loadTokens() {
    FILE *fp;
    char line[256];
    int i = 0;
    
    fp = fopen("tokens.txt", "r");
    if (fp == NULL) {
        printf("Error opening tokens file.\n");
        exit(1);
    }
    
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (i >= MAX_TOKENS) {
            printf("Error: Too many tokens.\n");
            exit(1);
        }
        tokens[i].text = strdup(line);
        tokens[i].value = rand() % 100;
        i++;
    }
    
    fclose(fp);
}

void printFortune() {
    int fortuneIndex = rand() % numFortunes;
    int tokenIndex = rand() % numTokens;
    printf("%s %s %d\n", fortunes[fortuneIndex].text, tokens[tokenIndex].text, tokens[tokenIndex].value);
}

int main() {
    srand(time(NULL));
    
    loadFortunes();
    loadTokens();
    
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Press Enter to receive your fortune.\n");
    fflush(stdout);
    fgets(NULL, 0, stdin);
    
    printFortune();
    
    return 0;
}