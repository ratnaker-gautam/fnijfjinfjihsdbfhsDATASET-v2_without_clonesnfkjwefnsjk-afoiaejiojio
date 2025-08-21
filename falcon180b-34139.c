//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: grateful
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define MAX_CARDS 52

typedef struct card{
    char suit[10];
    char value[10];
}card;

void initDeck(card deck[]);
void shuffleDeck(card deck[]);
void dealCard(card deck[], card hand[], int *topCard);
int compareCards(card hand1[], card hand2[]);
void displayHand(card hand[], int handSize);

int main(){
    card deck[MAX_CARDS];
    card playerHand[7];
    card computerHand[7];
    int playerScore, computerScore;
    int topCard = 0;
    int i = 0;
    initDeck(deck);
    shuffleDeck(deck);
    dealCard(deck, playerHand, &topCard);
    dealCard(deck, computerHand, &topCard);
    playerScore = evaluateHand(playerHand);
    computerScore = evaluateHand(computerHand);
    if(playerScore > computerScore){
        printf("You win!\n");
    }
    else if(computerScore > playerScore){
        printf("You lose.\n");
    }
    else{
        printf("It's a tie!\n");
    }
    return 0;
}

void initDeck(card deck[]){
    int i = 0;
    char suits[4] = {'C', 'D', 'H', 'S'};
    char values[13] = {'A', '2', '3', '4', '5', '6', '7', '8', '9', '10', 'J', 'Q', 'K'};
    for(i = 0; i < 4; i++){
        strcpy(deck[i].suit, suits[i]);
        strcpy(deck[i].value, values[i]);
    }
    for(i = 4; i < MAX_CARDS; i++){
        deck[i].suit[0] = suits[i % 4];
        deck[i].value[0] = values[i % 13];
    }
}

void shuffleDeck(card deck[]){
    int i = 0, j = 0;
    for(i = 0; i < MAX_CARDS - 1; i++){
        j = rand() % (MAX_CARDS - i) + i;
        card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCard(card deck[], card hand[], int *topCard){
    int i = 0;
    for(i = 0; i < 7; i++){
        strcpy(hand[*topCard].suit, deck[*topCard].suit);
        strcpy(hand[*topCard].value, deck[*topCard].value);
        (*topCard)++;
    }
}

int compareCards(card hand1[], card hand2[]){
    int i = 0;
    while(i < 7){
        if(hand1[i].value[0] > hand2[i].value[0]){
            return 1;
        }
        else if(hand1[i].value[0] < hand2[i].value[0]){
            return -1;
        }
        i++;
    }
    return 0;
}

void displayHand(card hand[], int handSize){
    int i = 0;
    printf("Your hand:\n");
    for(i = 0; i < handSize; i++){
        printf("%s of %s\n", hand[i].value, hand[i].suit);
    }
}

int evaluateHand(card hand[]){
    int score = 0;
    int i = 0;
    while(i < 7){
        if(hand[i].value[0] == 'A' || hand[i].value[0] == 'K' || hand[i].value[0] == 'Q' || hand[i].value[0] == 'J'){
            score += 10;
        }
        else if(hand[i].value[0] == '10'){
            score += 10;
        }
        else{
            score += hand[i].value[0] - '0';
        }
        i++;
    }
    return score;
}