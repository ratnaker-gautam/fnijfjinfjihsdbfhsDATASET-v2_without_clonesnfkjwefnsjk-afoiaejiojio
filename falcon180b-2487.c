//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: decentralized
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>
#include<pthread.h>
#include<semaphore.h>
#define N 1000
#define L 10
double x[N],y[N],vx[N],vy[N],fx[N],fy[N];
int count=0;
sem_t mutex;
void init(){
    int i;
    for(i=0;i<N;i++){
        x[i]=rand()%(L*2)-L;
        y[i]=rand()%(L*2)-L;
        vx[i]=rand()%100-50;
        vy[i]=rand()%100-50;
    }
}
void draw(int i){
    int j;
    for(j=0;j<N;j++){
        if(j!=i){
            double dx=x[i]-x[j];
            double dy=y[i]-y[j];
            double r=sqrt(dx*dx+dy*dy);
            if(r<L){
                double vdx=vx[i]-vx[j];
                double vdy=vy[i]-vy[j];
                double nx=dx/r;
                double ny=dy/r;
                fx[i]+=2*vdx*nx;
                fy[i]+=2*vdy*ny;
            }
        }
    }
}
void forces(){
    int i;
    for(i=0;i<N;i++){
        fx[i]/=count;
        fy[i]/=count;
        x[i]+=fx[i];
        y[i]+=fy[i];
        if(x[i]<0) x[i]+=L;
        else if(x[i]>L) x[i]-=L;
        if(y[i]<0) y[i]+=L;
        else if(y[i]>L) y[i]-=L;
        vx[i]+=fx[i];
        vy[i]+=fy[i];
    }
}
void *runner(void *param){
    int i=*(int*)param;
    while(1){
        draw(i);
        forces();
        count++;
        usleep(10000);
    }
}
int main(){
    int i,j;
    srand(time(0));
    init();
    sem_init(&mutex,0,1);
    pthread_t thread_id[N];
    for(i=0;i<N;i++){
        pthread_create(&thread_id[i],NULL,runner,(void*)&i);
    }
    for(i=0;i<N;i++){
        pthread_join(thread_id[i],NULL);
    }
    return 0;
}