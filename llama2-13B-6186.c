//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 50
#define MAX_LINE_LENGTH 100

struct Knight {
    char name[MAX_NAME_LENGTH];
    char line[MAX_LINE_LENGTH];
    int wordCount;
};

void addKnight(struct Knight *knight, char *name, char *line) {
    strcpy(knight->name, name);
    strcpy(knight->line, line);
    knight->wordCount = countWords(line);
}

int countWords(char *line) {
    int wordCount = 0;
    char *token;

    token = strtok(line, " ");

    while (token != NULL) {
        wordCount++;
        token = strtok(NULL, " ");
    }

    return wordCount;
}

int main() {
    struct Knight knights[5];

    // Add knights to the list
    addKnight(&knights[0], "Sir Cedric of Tidworth", "I am a brave knight.");
    addKnight(&knights[1], "Sir Gawain of Orkney", "I am a noble knight.");
    addKnight(&knights[2], "Sir Percival of Shallowford", "I am a gallant knight.");
    addKnight(&knights[3], "Sir Lancelot of the Lake", "I am a chivalrous knight.");
    addKnight(&knights[4], "Sir Tristan of Cornwall", "I am a loyal knight.");

    // Print the word count for each knight
    for (int i = 0; i < 5; i++) {
        printf("Sir %s of %s has %d words in his line.\n", knights[i].name, knights[i].line, knights[i].wordCount);
    }

    return 0;
}