//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5 //size of the bingo card

//function to print the bingo card
void print_card(int card[SIZE][SIZE]) {
    int i, j;
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

//function to generate a random number between 1 and 75
int rand_num() {
    return rand() % 75 + 1;
}

//function to check if a line is complete
int check_line(int card[SIZE][SIZE], int line) {
    int i;
    for(i=0; i<SIZE; i++) {
        if(card[line][i]!= rand_num()) {
            return 0;
        }
    }
    return 1;
}

//function to check if the card is complete
int check_card(int card[SIZE][SIZE]) {
    int i, j;
    for(i=0; i<SIZE; i++) {
        if(!check_line(card, i)) {
            return 0;
        }
    }
    for(i=0; i<SIZE; i++) {
        if(!check_line(card, i*SIZE)) {
            return 0;
        }
    }
    return 1;
}

//function to mark a number on the card
void mark_card(int card[SIZE][SIZE], int num) {
    int i, j;
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            if(card[i][j] == num) {
                card[i][j] = -1;
            }
        }
    }
}

//main function
int main() {
    int card[SIZE][SIZE];
    int i, j, k, l;
    int complete = 0;
    srand(time(NULL));

    //initialize the bingo card with random numbers
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            card[i][j] = rand_num();
        }
    }

    //print the initial bingo card
    printf("Initial Bingo Card:\n");
    print_card(card);

    //check if the card is already complete
    if(check_card(card)) {
        printf("Congratulations! You have won.\n");
        return 0;
    }

    //start the game loop
    while(1) {
        int num = rand_num();
        printf("The number called is: %d\n", num);

        //mark the number on the card
        mark_card(card, num);

        //print the updated bingo card
        printf("Updated Bingo Card:\n");
        print_card(card);

        //check if a line is complete
        for(i=0; i<SIZE; i++) {
            if(check_line(card, i)) {
                printf("Line %d is complete.\n", i+1);
            }
        }

        //check if the card is complete
        if(check_card(card)) {
            printf("Congratulations! You have won.\n");
            break;
        }
    }

    return 0;
}