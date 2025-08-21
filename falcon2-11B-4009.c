//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: relaxed
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<time.h>

// Function to read a text file and return a string
char* read_file(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char* str = (char*) malloc(sizeof(char) * (strlen(filename) + 1));
    fgets(str, strlen(filename) + 1, file);
    fclose(file);
    return str;
}

// Function to count the number of occurrences of a word in a string
int count_word(char* str, char* word) {
    int count = 0;
    char* token = strtok(str, " ");
    while (token!= NULL) {
        if (strcmp(token, word) == 0) {
            count++;
            token = strtok(NULL, " ");
        }
    }
    return count;
}

// Function to find the top 5 most used words in a string
void find_top_words(char* str, char* filename) {
    char* words[5];
    int counts[5];
    char* token;
    int i, j;

    for (i = 0; i < 5; i++) {
        counts[i] = 0;
        words[i] = (char*) malloc(sizeof(char) * (strlen(filename) + 1));
        words[i][0] = '\0';
    }

    token = strtok(str, " ");
    while (token!= NULL) {
        for (j = 0; j < 5; j++) {
            if (strcmp(token, words[j]) == 0) {
                counts[j]++;
                break;
            }
        }
        token = strtok(NULL, " ");
    }

    for (i = 0; i < 5; i++) {
        if (counts[i] > 0) {
            printf("%s: %d\n", words[i], counts[i]);
        }
    }
    free(words[0]);
    free(words[1]);
    free(words[2]);
    free(words[3]);
    free(words[4]);
}

int main() {
    char* filename = "sample.txt";
    char* text = read_file(filename);
    find_top_words(text, filename);
    free(text);
    return 0;
}