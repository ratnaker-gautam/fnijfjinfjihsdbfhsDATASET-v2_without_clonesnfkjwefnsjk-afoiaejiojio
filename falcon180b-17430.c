//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 20

int main(){
    int arr[SIZE][SIZE];
    int player = 0;
    int computer = 1;
    int choice;
    int flag = 0;
    int count = 0;
    int i, j;
    srand(time(0));
    for(i=0;i<SIZE;i++){
        for(j=0;j<SIZE;j++){
            arr[i][j] = rand()%2;
        }
    }
    while(flag == 0){
        system("clear");
        printf("\n");
        printf("Player 1: X and Player 2: O\n\n");
        printf("Score: Player 1: %d and Player 2: %d\n",player,computer);
        printf("\n");
        for(i=0;i<SIZE;i++){
            for(j=0;j<SIZE;j++){
                if(arr[i][j] == 1){
                    printf("O ");
                }
                else if(arr[i][j] == 2){
                    printf("X ");
                }
                else{
                    printf("_ ");
                }
            }
            printf("\n");
        }
        if(player == 1){
            printf("\n");
            printf("Player 1's Turn\n");
            printf("Enter your choice: ");
            scanf("%d",&choice);
            i = choice/3;
            j = choice%3;
            if(arr[i][j]!= 0){
                printf("\n");
                printf("Sorry the cell (%d,%d) is already filled\n",i,j);
                printf("\n");
                getchar();
            }
            else{
                if(arr[i][j] == 0){
                    arr[i][j] = 2;
                    player++;
                }
                else{
                    arr[i][j] = 1;
                    computer++;
                }
                count++;
            }
        }
        else if(player == 2){
            printf("\n");
            printf("Player 2's Turn\n");
            do{
                i = rand()%SIZE;
                j = rand()%SIZE;
            }while(arr[i][j]!= 0);
            arr[i][j] = 1;
            computer++;
            count++;
        }
        if(count == SIZE*SIZE){
            flag = 1;
        }
        else{
            player = (player == 1)? 2 : 1;
            count = 0;
        }
    }
    if(player == 1){
        printf("\n");
        printf("Player 1 has won\n");
    }
    else{
        printf("\n");
        printf("Player 2 has won\n");
    }
    return 0;
}