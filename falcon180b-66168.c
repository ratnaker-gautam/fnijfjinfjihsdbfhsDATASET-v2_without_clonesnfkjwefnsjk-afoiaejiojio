//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORD_LEN 20
#define MAX_SENTENCE_LEN 100
#define MAX_DATE_STR_LEN 20

typedef struct {
    char day[MAX_DATE_STR_LEN];
    char month[MAX_DATE_STR_LEN];
    char year[MAX_DATE_STR_LEN];
} Date;

char* get_next_word(char* str) {
    char* word = strtok(str, ",.?!;:-_\"'");
    while (word == NULL) {
        str += strlen(str) + 1;
        word = strtok(str, ",.?!;:-_\"'");
    }
    return word;
}

int is_valid_date(char* date_str, Date* date) {
    int day, month, year;
    if (sscanf(date_str, "%d-%d-%d", &day, &month, &year)!= 3) {
        return 0;
    }
    if (day < 1 || day > 31) {
        return 0;
    }
    if (month < 1 || month > 12) {
        return 0;
    }
    if (year < 1000 || year > 9999) {
        return 0;
    }
    date->day[0] = '\0';
    date->month[0] = '\0';
    date->year[0] = '\0';
    sprintf(date->day, "%d", day);
    sprintf(date->month, "%d", month);
    sprintf(date->year, "%d", year);
    return 1;
}

int is_valid_sentence(char* sentence) {
    char* word = get_next_word(sentence);
    while (word!= NULL) {
        if (strlen(word) > MAX_WORD_LEN) {
            return 0;
        }
        if (!isalpha(word[0])) {
            return 0;
        }
        word = get_next_word(NULL);
    }
    return 1;
}

int main() {
    char sentence[MAX_SENTENCE_LEN];
    Date date;
    int valid_sentence = 0;
    int valid_date = 0;
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LEN, stdin);
    sentence[strcspn(sentence, "\n")] = '\0';
    valid_sentence = is_valid_sentence(sentence);
    if (valid_sentence) {
        printf("Enter a date (dd-mm-yyyy): ");
        fgets(sentence, MAX_SENTENCE_LEN, stdin);
        sentence[strcspn(sentence, "\n")] = '\0';
        valid_date = is_valid_date(sentence, &date);
        if (valid_date) {
            printf("Valid sentence and date entered.\n");
        } else {
            printf("Invalid date entered.\n");
        }
    } else {
        printf("Invalid sentence entered.\n");
    }
    return 0;
}