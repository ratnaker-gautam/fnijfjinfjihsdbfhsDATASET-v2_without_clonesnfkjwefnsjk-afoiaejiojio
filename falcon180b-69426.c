//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define TRUE 1
#define FALSE 0

char file_contents[MAX_LINE_LENGTH];

int main() {
    FILE* file;
    char line[MAX_LINE_LENGTH];
    int line_number = 1;
    int in_quote = FALSE;
    int in_character_speech = FALSE;
    char current_character_speaking[MAX_LINE_LENGTH];

    file = fopen("romeo_and_juliet.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        strcat(file_contents, line);
        strcat(file_contents, "\n");
    }

    fclose(file);

    char* token;
    char* delimiter = ",.!?;:\"'()[]{}<>";

    token = strtok(file_contents, delimiter);

    while (token!= NULL) {
        if (strlen(token) > 0 && token[0] == '"') {
            in_quote =!in_quote;
        } else if (in_quote) {
            if (in_character_speech) {
                strcat(current_character_speaking, token);
                strcat(current_character_speaking, " ");
            } else {
                printf("%s", token);
            }
        } else if (token[0] == '-' && token[1] == '-') {
            printf("\n");
        } else if (token[0] == '-' && token[1] == '>') {
            in_character_speech = TRUE;
            printf("%s: ", token + 2);
        } else if (token[0] == '-' && token[1] == '<') {
            in_character_speech = FALSE;
        } else if (token[0] == 'R' || token[0] == 'r') {
            printf("Romeo: ");
        } else if (token[0] == 'J' || token[0] == 'j') {
            printf("Juliet: ");
        } else {
            printf("%s ", token);
        }

        token = strtok(NULL, delimiter);
    }

    return 0;
}