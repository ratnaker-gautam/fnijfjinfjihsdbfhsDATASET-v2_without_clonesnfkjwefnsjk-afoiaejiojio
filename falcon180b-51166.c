//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_periodic_table() {
    int i, j;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 18; j++) {
            printf(" ");
        }
        printf("\n");
    }
    printf("+----+----+----+----+----+----+----+\n");
    printf("|    |    |    |    |    |    |    |\n");
    printf("+====+====+====+====+====+====+====+\n");
    printf("|    |    |    |    |    |    |    |\n");
    printf("+----+----+----+----+----+----+----+\n");
}

void fill_table(int table[8][18]) {
    int i, j;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 18; j++) {
            table[i][j] = rand() % 10;
        }
    }
}

int main() {
    int table[8][18];
    int i, j, k, correct_answers = 0;
    char answer;
    srand(time(NULL));
    fill_table(table);
    print_periodic_table();
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 18; j++) {
            printf(" %d ", table[i][j]);
        }
        printf("\n");
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 18; j++) {
            printf("? ");
        }
        printf("\n");
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 18; j++) {
            scanf("%c", &answer);
            if (answer == '?' && table[i][j] == 0) {
                correct_answers++;
            } else if (answer!= '?' && answer!= '0' && answer!= '1' && answer!= '2' && answer!= '3' && answer!= '4' && answer!= '5' && answer!= '6' && answer!= '7' && answer!= '8' && answer!= '9') {
                printf("Invalid input!\n");
                return 1;
            }
        }
    }
    printf("You got %d correct answers out of %d.\n", correct_answers, 8 * 18);
    return 0;
}