//Falcon2-11B DATASET v1.0 Category: Ebook reader ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1000

void read_ebook(const char* filename, char* text) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    int len = fread(text, 1, MAX_LEN, file);
    fclose(file);

    if (len < 0) {
        printf("Error reading file\n");
        exit(1);
    }
}

void print_text(const char* text) {
    printf("Dear Watson,\n\n");
    printf("I have just finished reading a fascinating case of the murder of Mr. James Ryder.");
    printf("The entire affair is most perplexing, and I am at a loss to explain the strange events.");
    printf("It seems that the victim was struck down by an unknown assailant, who made off with his");
    printf("valuable collection of rare coins. The only clue that we have is a note left by the");
    printf("murderer, which reads: 'The game is afoot.'\n\n");
    printf("I am confident that you will join me in this investigation, as your assistance has");
    printf("been invaluable in the past. I look forward to hearing from you soon.\n\n");
    printf("Yours faithfully,\n");
    printf("Sherlock Holmes\n");
}

int main() {
    char filename[100];
    printf("Enter the name of the ebook file: ");
    fgets(filename, sizeof(filename), stdin);

    char text[MAX_LEN];

    read_ebook(filename, text);

    if (strstr(text, "Sherlock")!= NULL) {
        print_text(text);
    } else {
        printf("No mention of Sherlock Holmes found in the ebook.\n");
    }

    return 0;
}