//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024
#define MAX_WORDS 100
#define DELIMITERS " ,.!?;:\n\r"

struct Knight {
    char name[MAX_LENGTH];
    char quest[MAX_LENGTH];
    int courage;
};

void str_to_lower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void display_knight_info(struct Knight knight) {
    printf("Behold the noble knight, Sir %s!\n", knight.name);
    printf("His quest: %s\n", knight.quest);
    printf("Courage Level: %d\n\n", knight.courage);
}

void parse_text(char *text, struct Knight *knights, int *n) {
    char *word;
    int index = 0;
  
    word = strtok(text, DELIMITERS);
    while (word != NULL) {
        if (index < MAX_WORDS) {
            // Process the word as necessary; here we assume the word is the knight's name
            strncpy(knights[index].name, word, MAX_LENGTH);
            knights[index].courage = rand() % 100;  // Assign a random courage level
            snprintf(knights[index].quest, MAX_LENGTH, "To seek the Holy Grail");
            index++;
        }
        word = strtok(NULL, DELIMITERS);
    }
    *n = index;
}

void read_parchment(const char *filename, char *text) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open parchment");
        exit(EXIT_FAILURE);
    }
    
    fread(text, sizeof(char), MAX_LENGTH, file);
    fclose(file);
}

int main() {
    struct Knight knights[MAX_WORDS];
    char text[MAX_LENGTH];
    int knight_count;

    // Read the parchment (file) which contains the names of knights
    read_parchment("knights.txt", text);
  
    // Parse the text to find knights' names and assign them quests
    parse_text(text, knights, &knight_count);

    // Display the information of each knight
    printf("Gather ye round, good folk,\n");
    printf("For I shall speak of valorous knights!\n\n");
    
    for (int i = 0; i < knight_count; i++) {
        display_knight_info(knights[i]);
    }

    printf("These gallant souls roam the realms,\n");
    printf("In search of honor, and glory, and adventure!\n");

    return 0;
}