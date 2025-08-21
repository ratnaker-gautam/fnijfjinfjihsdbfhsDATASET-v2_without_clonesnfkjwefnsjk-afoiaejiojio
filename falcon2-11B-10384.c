//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generate_random_deck() {
    srand(time(0));
    
    for (int i = 0; i < 52; i++) {
        int random_card = rand() % 13 + 1;
        
        if (random_card == 1) {
            printf("! Ace of ");
        } else if (random_card == 11) {
            printf("! Jack of ");
        } else if (random_card == 12) {
            printf("! Queen of ");
        } else if (random_card == 13) {
            printf("! King of ");
        }
        
        switch (random_card) {
            case 2:
                printf(" 2 of ");
                break;
            case 3:
                printf(" 3 of ");
                break;
            case 4:
                printf(" 4 of ");
                break;
            case 5:
                printf(" 5 of ");
                break;
            case 6:
                printf(" 6 of ");
                break;
            case 7:
                printf(" 7 of ");
                break;
            case 8:
                printf(" 8 of ");
                break;
            case 9:
                printf(" 9 of ");
                break;
            case 10:
                printf(" 10 of ");
                break;
            case 11:
                printf(" Jack of ");
                break;
            case 12:
                printf(" Queen of ");
                break;
            case 13:
                printf(" King of ");
                break;
        }
        
        printf("%d\n", random_card);
    }
}

int main() {
    printf("Welcome to Shocked Poker!\n");
    
    printf("Generating a random deck...\n");
    generate_random_deck();
    
    printf("Shocked! The deck has been generated!\n");
    
    return 0;
}