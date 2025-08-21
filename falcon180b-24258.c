//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#define MAX_WORDS 1000

typedef struct {
    char english[50];
    char alien[50];
} word_t;

word_t dictionary[MAX_WORDS];
int num_words = 0;

void load_dictionary(char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        return;
    }

    char line[100];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char* token = strtok(line, ",");
        if (token == NULL) {
            continue;
        }

        strcpy(dictionary[num_words].english, token);
        token = strtok(NULL, ",");
        if (token == NULL) {
            continue;
        }

        strcpy(dictionary[num_words].alien, token);
        num_words++;
    }

    fclose(fp);
}

int binary_search(char* word) {
    int low = 0;
    int high = num_words - 1;

    while (low <= high) {
        int mid = (low + high) / 2;

        int cmp = strcmp(word, dictionary[mid].english);
        if (cmp == 0) {
            return mid;
        } else if (cmp < 0) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    return -1;
}

void translate_sentence(char* sentence) {
    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        int index = binary_search(token);
        if (index!= -1) {
            printf("%s ", dictionary[index].alien);
        } else {
            printf("%s ", token);
        }

        token = strtok(NULL, " ");
    }
    printf("\n");
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <dictionary_file> <sentence>\n", argv[0]);
        return 1;
    }

    load_dictionary(argv[1]);

    char sentence[1000];
    printf("Enter a sentence to translate: ");
    fgets(sentence, sizeof(sentence), stdin);

    translate_sentence(sentence);

    return 0;
}