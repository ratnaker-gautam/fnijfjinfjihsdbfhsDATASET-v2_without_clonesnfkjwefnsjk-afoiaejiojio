//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char *name;
    char *address;
    char *phone;
    char *email;
} Person;

typedef struct {
    char *word;
    int count;
} WordCount;

char *read_line(FILE *fp) {
    char line[MAX_LINE_LENGTH];
    fgets(line, MAX_LINE_LENGTH, fp);
    return strdup(line);
}

int compare_words(const void *a, const void *b) {
    WordCount *w1 = (WordCount *) a;
    WordCount *w2 = (WordCount *) b;
    return w2->count - w1->count;
}

void print_word_counts(WordCount *counts, int num_words) {
    printf("Word Counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", counts[i].word, counts[i].count);
    }
}

int main() {
    FILE *fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    char *line = read_line(fp);
    Person person = { NULL, NULL, NULL, NULL };

    while (line!= NULL) {
        if (strstr(line, "Name:")!= NULL) {
            char *name = strtok(line, " ");
            person.name = strdup(name);
        } else if (strstr(line, "Address:")!= NULL) {
            char *address = strtok(line, " ");
            person.address = strdup(address);
        } else if (strstr(line, "Phone:")!= NULL) {
            char *phone = strtok(line, " ");
            person.phone = strdup(phone);
        } else if (strstr(line, "Email:")!= NULL) {
            char *email = strtok(line, " ");
            person.email = strdup(email);
        }

        free(line);
        line = read_line(fp);
    }

    fclose(fp);

    printf("Name: %s\n", person.name);
    printf("Address: %s\n", person.address);
    printf("Phone: %s\n", person.phone);
    printf("Email: %s\n", person.email);

    return 0;
}