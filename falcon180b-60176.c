//Falcon-180B DATASET v1.0 Category: Table Game ; Style: puzzling
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<ctype.h>

#define SIZE 10

void generateTable();
void printTable();
void playGame();
int checkWin();

int table[SIZE][SIZE] = {{0}};

int main()
{
    srand(time(NULL));
    generateTable();
    playGame();
    return 0;
}

void generateTable()
{
    int i, j, count = 0;
    char ch;

    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            do
            {
                ch = rand() % 26 + 'a';
            } while(table[i][j] == ch);

            table[i][j] = ch;
            count++;

            if(count == SIZE*SIZE)
                break;
        }
    }
}

void printTable()
{
    int i, j;

    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            printf("%c ", table[i][j]);
        }
        printf("\n");
    }
}

void playGame()
{
    int i, j, choice, count = 0;
    char ch;

    printf("Welcome to the C Table Game!\n");
    printf("The table has %d rows and %d columns.\n", SIZE, SIZE);
    printf("Each cell contains a letter from a to z.\n");

    while(1)
    {
        printf("Enter your choice (row and column): ");
        scanf("%d%d", &i, &j);

        if(table[i-1][j-1] == 'a' || table[i-1][j-1] == 'A')
        {
            printf("Invalid choice! Please try again.\n");
            continue;
        }

        ch = tolower(table[i-1][j-1]);
        printf("You have chosen %c.\n", ch);

        if(ch == 'z' || ch == 'Z')
        {
            printf("Congratulations! You have won the game!\n");
            break;
        }

        count++;
        if(count == SIZE*SIZE)
        {
            printf("Sorry, you have lost the game.\n");
            break;
        }
    }
}

int checkWin()
{
    int i, j;

    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            if(table[i][j]!= 'z' && table[i][j]!= 'Z')
                return 0;
        }
    }

    return 1;
}