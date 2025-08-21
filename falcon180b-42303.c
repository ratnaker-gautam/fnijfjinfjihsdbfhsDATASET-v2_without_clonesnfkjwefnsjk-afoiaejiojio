//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: random
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<ctype.h>

typedef struct card{
    char rank;
    char suit;
}card;

void init_deck(card deck[]){
    int i;
    for(i=0;i<52;i++){
        deck[i].rank=i%13+1;
        deck[i].suit=i/13;
    }
}

void shuffle_deck(card deck[]){
    int i,j;
    srand(time(NULL));
    for(i=0;i<52;i++){
        j=rand()%52;
        card temp=deck[i];
        deck[i]=deck[j];
        deck[j]=temp;
    }
}

void deal_card(card deck[],int top_card,card hand[]){
    int i;
    for(i=0;i<5;i++){
        hand[i].rank=deck[top_card].rank;
        hand[i].suit=deck[top_card].suit;
        top_card++;
    }
}

int compare_hands(card hand1[],card hand2[]){
    int i;
    for(i=0;i<5;i++){
        if(hand1[i].rank>hand2[i].rank){
            return 1;
        }
        else if(hand1[i].rank<hand2[i].rank){
            return -1;
        }
    }
    return 0;
}

void display_hand(card hand[]){
    int i;
    for(i=0;i<5;i++){
        printf("%c%c ",hand[i].rank,hand[i].suit);
    }
    printf("\n");
}

int main(){
    card deck[52];
    card hand1[5];
    card hand2[5];
    int top_card=0;
    int i,j;
    init_deck(deck);
    shuffle_deck(deck);
    deal_card(deck,top_card,hand1);
    deal_card(deck,top_card,hand2);
    printf("Player 1's hand:\n");
    display_hand(hand1);
    printf("Player 2's hand:\n");
    display_hand(hand2);
    if(compare_hands(hand1,hand2)==1){
        printf("Player 1 wins!\n");
    }
    else if(compare_hands(hand1,hand2)==-1){
        printf("Player 2 wins!\n");
    }
    else{
        printf("It's a tie!\n");
    }
    return 0;
}