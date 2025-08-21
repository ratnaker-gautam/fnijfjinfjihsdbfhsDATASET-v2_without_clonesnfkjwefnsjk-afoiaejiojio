//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LETTERS 1000

typedef struct {
    char letter;
    int love_score;
} letter_t;

letter_t love_letters[MAX_LETTERS];
int checksum = 0;

void initialize_love_letters() {
    int i;
    for (i = 0; i < MAX_LETTERS; i++) {
        love_letters[i].letter = 'A' + i;
        if (i == 'E' || i == 'I' || i == 'O' || i == 'U') {
            love_letters[i].love_score = 1;
        } else {
            love_letters[i].love_score = 0;
        }
    }
}

int get_love_score(char c) {
    int i;
    for (i = 0; i < MAX_LETTERS; i++) {
        if (love_letters[i].letter == c) {
            return love_letters[i].love_score;
        }
    }
    return -1;
}

int calculate_checksum(char *love_letter) {
    int i;
    for (i = 0; love_letter[i] != '\0'; i++) {
        int love_score = get_love_score(love_letter[i]);
        if (love_score != -1) {
            checksum += love_score;
        }
    }
    return checksum;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <love_letter>\n", argv[0]);
        return 1;
    }

    initialize_love_letters();

    int love_checksum = calculate_checksum(argv[1]);

    printf("The checksum of your love letter is: %d\n", love_checksum);

    return 0;
}