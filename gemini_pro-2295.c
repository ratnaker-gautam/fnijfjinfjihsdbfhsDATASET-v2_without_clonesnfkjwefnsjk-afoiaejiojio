//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define M 4
#define N 4

int dir[M][N]={{1} , {0,1} , {1,0} , {0,1}};

int a[M][N]={{1,1,1,1}, {1,0,0,1}, {1,1,1,1}, {1,1,0,1}};
int s[M][N]={{1}};

void p(int x,int y){
  for(int i=0; i<M; i++){
    for(int j=0; j<N; j++){   
      printf("%3d",a[i][j]);
    }
    printf("\n");
  }
}

void r(int x, int y, int d){
  s[x][y]=2;
  a[x][y]=0;
  while(1){
    if(x+dir[d][0]>=0 && x+dir[d][0]<M && y+dir[d][1]>=0 && y+dir[d][1]<N){
      if(a[x+dir[d][0]][y+dir[d][1]]==1 && s[x+dir[d][0]][y+dir[d][1]]==1){
        r(x+dir[d][0],y+dir[d][1],d);
      }
      else{ 
        d++;
      }
    }
    else{ 
      d++;
    }
    if(d==4) break;
  }
  if(d==4){
    if(x-1>=0 && a[x-1][y]==0 && s[x-1][y]==2){
      d=0;
      r(x-1,y,d);
    }
    else if(y+1<N && a[x][y+1]==0 && s[x][y+1]==2){
      d=1;
      r(x,y+1,d);
    }
    else if(x+1<M && a[x+1][y]==0 && s[x+1][y]==2){
      d=2;
      r(x+1,y,d);
    }
    else if(y-1>=0 && a[x][y-1]==0 && s[x][y-1]==2) {
      d=3;
      r(x,y-1,d);
    }
  }
  a[x][y]=2;
}

int main(){
  srand(time(0));
  for(int i=0; i<M; i++){
    for(int j=0; j<N; j++){
      if(rand()%2==0) a[i][j]=0;
    }
  }
  r(1,1,rand()%4);
  p(0,0);
  return 0;
}