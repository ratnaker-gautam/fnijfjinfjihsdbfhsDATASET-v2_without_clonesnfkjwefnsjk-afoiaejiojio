//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

struct Line {
    char text[MAX_LENGTH];
    int wordCount;
};

struct Line lines[MAX_LINES];

void countWords(struct Line *line) {
    char *token;
    int count = 0;
    token = strtok(line->text, " ");
    
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    
    line->wordCount = count;
}

void surrealizeText(char *input, char *output) {
    strcat(output, "In the land of swirling shadows, where thoughts flutter like moths ");
    strcat(output, "around a flame of forgotten dreams, \nA whispering echo does strum the strings ");
    strcat(output, "of words yet to be spoken. \nA time paradox, twisted and entwined. \n");
    
    strcat(output, "Words fly like confetti in a storm of laughter. ");
    strcat(output, "Each line is a ribbon of silver mist, capturing the soul's jest. \n");
    
    strcat(output, "What reality lies beyond the curtain of perception? \n");
    strcat(output, "Look carefully, and you might find the windows to see it are merely painted.\n");
}

void readFile(const char *filename, int *lineCount) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Cannot open the file %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    while (fgets(lines[*lineCount].text, sizeof(lines[*lineCount].text), file) != NULL) {
        lines[*lineCount].text[strcspn(lines[*lineCount].text, "\n")] = 0;
        countWords(&lines[*lineCount]);
        (*lineCount)++;
    }
    
    fclose(file);
}

void displaySurrealSummary(int lineCount) {
    printf("Surreal Summary:\n\n");
    for (int i = 0; i < lineCount; i++) {
        char surrealText[1024] = "";
        surrealizeText(lines[i].text, surrealText);
        printf("%s\n", surrealText);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <inputfile.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    int lineCount = 0;
    readFile(argv[1], &lineCount);
    
    printf("Number of lines read: %d\n", lineCount);
    printf("Each line has been woven into the fabric of surrealism.\n");
    
    displaySurrealSummary(lineCount);
    
    return EXIT_SUCCESS;
}