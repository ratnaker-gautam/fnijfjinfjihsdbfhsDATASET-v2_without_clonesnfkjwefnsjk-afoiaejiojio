//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

typedef struct {
    int x, y;
} i2d;

#define mx(a, b) ((a)>(b)?(a):(b))
#define mn(a, b) ((a)<(b)?(a):(b))
#define abs(a) ((a)<0?-(a):a)
#define randm(a, b) ((rand()%(b-a))+a)

void print(int w, int h, char *m){
    for(int y=0;y<h;++y){
        for(int x=0;x<w;++x){
            printf("%c", m[y*w+x]);
        }
        putchar('\n');
    }
}

char m[100*100];

i2d shk[4]={{-1,0},{1,0},{0,-1},{0,1}};

int main() {
    int w=32, h=16, tx, ty;
    srand(0);
    
    for(int y=0;y<h;++y){
        for(int x=0;x<w;++x){
            m[y*w+x]='X';
        }
    }
    
    i2d s={randm(1,w-2),randm(1,h-2)};
    i2d e;

    m[s.y*w+s.x]='S';
    int i=0;
    while(i==0){ 
        do{
            tx=randm(1,w-2);
            ty=randm(1,h-2);
        }while(m[ty*w+tx]!='X');
        e.x=tx;
        e.y=ty;
        
        int ct=0;
        for(int d=0;d<4;++d){
            int x=s.x+shk[d].x;
            int y=s.y+shk[d].y;
            if(x>=0 && y>=0 && x<w && y<h && m[y*w+x]=='X') ++ct;
        }
        
        if(ct==1){ i=1; }
        
    }

    m[e.y*w+e.x]='E';

    int stx=s.x, sty=s.y;
    m[sty*w+stx]='.';
    
    while(!(stx==e.x && sty==e.y)){
    
        int d=randm(0,4);

        int nx=stx+shk[d].x;
        int ny=sty+shk[d].y;
        if(nx>=0 && ny>=0 && nx<w && ny<h && m[ny*w+nx]=='X'){
            m[ny*w+nx]='.';
            m[sty*w+stx]='.';
            stx=nx;
            sty=ny;
        }
        
    }
    
    print(w,h,m);
    return 0;
}