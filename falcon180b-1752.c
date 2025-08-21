//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_WORD_COUNT 5000
#define MAX_CATEGORIES 10

typedef struct {
    char name[MAX_WORD_LENGTH];
    int count;
} Word;

typedef struct {
    char name[MAX_WORD_LENGTH];
    int count;
} Category;

typedef struct {
    Category categories[MAX_CATEGORIES];
    int category_count;
} PersonalFinancePlanner;

void initialize_planner(PersonalFinancePlanner* planner) {
    memset(planner, 0, sizeof(PersonalFinancePlanner));
}

void read_file(FILE* file, PersonalFinancePlanner* planner) {
    char line[MAX_LINE_LENGTH];
    Word words[MAX_WORD_COUNT];
    int word_count = 0;
    int category_index = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int word_start = 0;
        int word_length;

        while ((word_start < strlen(line)) && (isspace(line[word_start]))) {
            word_start++;
        }

        while ((word_start < strlen(line)) && (!isspace(line[word_start]))) {
            word_length = 0;

            while ((word_start + word_length < strlen(line)) && (!isspace(line[word_start + word_length]))) {
                word_length++;
            }

            if (word_count >= MAX_WORD_COUNT) {
                break;
            }

            if (word_length > MAX_WORD_LENGTH) {
                word_length = MAX_WORD_LENGTH;
            }

            strncpy(words[word_count].name, line + word_start, word_length);
            words[word_count].name[word_length] = '\0';

            if (category_index >= MAX_CATEGORIES) {
                break;
            }

            if (strcasecmp(words[word_count].name, "Income") == 0) {
                strcpy(planner->categories[category_index].name, "Income");
            } else if (strcasecmp(words[word_count].name, "Expense") == 0) {
                strcpy(planner->categories[category_index].name, "Expense");
            } else {
                strcpy(planner->categories[category_index].name, words[word_count].name);
            }

            category_index++;
            word_count++;
        }
    }
}

void print_planner(PersonalFinancePlanner* planner) {
    int i;

    for (i = 0; i < planner->category_count; i++) {
        printf("%s: %d\n", planner->categories[i].name, planner->categories[i].count);
    }
}

int main() {
    FILE* file;
    PersonalFinancePlanner planner;

    initialize_planner(&planner);

    file = fopen("personal_finance.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    read_file(file, &planner);

    fclose(file);

    print_planner(&planner);

    return 0;
}