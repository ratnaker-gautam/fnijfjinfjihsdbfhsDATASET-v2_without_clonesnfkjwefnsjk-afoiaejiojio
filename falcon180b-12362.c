//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Dennis Ritchie
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAX_ROWS 20
#define MAX_COLS 80
#define NUM_MONSTERS 10
#define NUM_ITEMS 20

typedef struct{
    int x,y,hp;
    char symbol;
}monster;

typedef struct{
    int x,y;
    char symbol;
}item;

void generateDungeon(char map[MAX_ROWS][MAX_COLS], int playerX, int playerY){
    int i,j;
    for(i=0;i<MAX_ROWS;i++){
        for(j=0;j<MAX_COLS;j++){
            map[i][j]='#';
        }
    }
    map[playerY][playerX]='@';
    srand(time(0));
    int numMonsters=rand()%(MAX_ROWS*MAX_COLS)/10;
    for(i=0;i<numMonsters;i++){
        monster m;
        m.x=rand()%MAX_ROWS;
        m.y=rand()%MAX_COLS;
        m.hp=rand()%10+1;
        m.symbol=rand()%6+1;
        map[m.x][m.y]=m.symbol;
    }
    int numItems=rand()%(MAX_ROWS*MAX_COLS)/5;
    for(i=0;i<numItems;i++){
        item it;
        it.x=rand()%MAX_ROWS;
        it.y=rand()%MAX_COLS;
        it.symbol=rand()%6+1;
        map[it.x][it.y]=it.symbol;
    }
}

void printDungeon(char map[MAX_ROWS][MAX_COLS]){
    int i,j;
    for(i=0;i<MAX_ROWS;i++){
        for(j=0;j<MAX_COLS;j++){
            printf("%c",map[i][j]);
        }
        printf("\n");
    }
}

int main(){
    char map[MAX_ROWS][MAX_COLS];
    int playerX=0,playerY=0;
    generateDungeon(map,playerX,playerY);
    printDungeon(map);
    return 0;
}