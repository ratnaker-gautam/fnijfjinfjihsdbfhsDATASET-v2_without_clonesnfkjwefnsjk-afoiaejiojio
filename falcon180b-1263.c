//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 80

struct word_t {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct word_t word_list[MAX_WORDS];
int num_words = 0;

void load_word_list(char *filename) {
    FILE *fp;
    char line[80];
    char *word;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open word list file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        word = strtok(line, " \t\r\n");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: word list is full.\n");
                exit(1);
            }
            strcpy(word_list[num_words].word, word);
            word_list[num_words].count = 0;
            num_words++;
            word = strtok(NULL, " \t\r\n");
        }
    }

    fclose(fp);
}

void process_message(char *message) {
    char *word;
    int i;

    message[strcspn(message, "\r\n")] = '\0'; // remove newline character

    for (i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            message[i] = tolower(message[i]);
        }
    }

    word = strtok(message, " \t\r\n");
    while (word!= NULL) {
        i = 0;
        while (i < num_words && strcmp(word, word_list[i].word)!= 0) {
            i++;
        }
        if (i < num_words) {
            word_list[i].count++;
        }
        word = strtok(NULL, " \t\r\n");
    }
}

void print_spam_score(char *message) {
    int i;
    int spam_score = 0;

    for (i = 0; i < num_words; i++) {
        if (word_list[i].count > 0) {
            spam_score += word_list[i].count;
        }
    }

    if (spam_score > 0) {
        printf("Message is spam with a score of %d\n", spam_score);
    } else {
        printf("Message is not spam\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <word_list_file> <message_file>\n", argv[0]);
        exit(1);
    }

    load_word_list(argv[1]);

    FILE *fp;
    char message[80];

    fp = fopen(argv[2], "r");
    if (fp == NULL) {
        printf("Error: could not open message file.\n");
        exit(1);
    }

    while (fgets(message, sizeof(message), fp)!= NULL) {
        process_message(message);
    }

    fclose(fp);

    print_spam_score(message);

    return 0;
}