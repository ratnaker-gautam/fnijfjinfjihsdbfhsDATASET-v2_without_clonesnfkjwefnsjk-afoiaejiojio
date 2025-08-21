//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: modular
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

// Function to generate a random number between 1 and 6
int rollDice(){
    return rand()%6 + 1;
}

// Function to print the result of the dice roll
void printResult(int result){
    switch(result){
        case 1:
            printf("You rolled a 1.\n");
            break;
        case 2:
            printf("You rolled a 2.\n");
            break;
        case 3:
            printf("You rolled a 3.\n");
            break;
        case 4:
            printf("You rolled a 4.\n");
            break;
        case 5:
            printf("You rolled a 5.\n");
            break;
        case 6:
            printf("You rolled a 6.\n");
            break;
    }
}

// Function to play the game
void playGame(){
    int playerScore = 0, computerScore = 0;
    int playerTurn = 1;
    int result;
    
    // Seed the random number generator with the current time
    srand(time(NULL));
    
    // Play until one player reaches 10 points
    while(playerScore < 10 && computerScore < 10){
        // Roll the dice for the player
        result = rollDice();
        printf("You rolled a %d.\n", result);
        playerScore += result;
        printf("Your score is now %d.\n", playerScore);
        
        // Check if the player has won
        if(playerScore >= 10){
            printf("You win!\n");
            break;
        }
        
        // Roll the dice for the computer
        result = rollDice();
        printf("The computer rolled a %d.\n", result);
        computerScore += result;
        printf("The computer's score is now %d.\n", computerScore);
        
        // Check if the computer has won
        if(computerScore >= 10){
            printf("The computer wins!\n");
            break;
        }
        
        // Alternate turns between the player and computer
        playerTurn =!playerTurn;
    }
    
    // Print the final scores
    printf("Your final score is %d.\n", playerScore);
    printf("The computer's final score is %d.\n", computerScore);
}

// Main function
int main(){
    playGame();
    return 0;
}