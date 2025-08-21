//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: Claude Shannon
#include <stdio.h>
#define MAX 1000
#define INF 999999
#define NODE 'O'
#define WALL 'X'
#define OPEN 'O'
#define CLOSE 'C'
int dx[4]={1,0,-1,0};
int dy[4]={0,1,0,-1};
struct pq_node{
int dist;
int x,y;
};
struct pq{
struct pq_node a[MAX];
int size;
}pq;
int dx1[8]={1,0,-1,0,1,-1,-1,1};
int dy1[8]={0,1,0,-1,1,-1,1,-1};
void init_pq()
{
pq.size=0;
}
void swap(struct pq_node *a,struct pq_node *b)
{
struct pq_node tmp;
tmp=*a;
*a=*b;
*b=tmp;
}
void min_heapify(int index)
{
int smallest=index;
int left=2*index+1;
int right=2*index+2;
if(left<pq.size&&pq.a[left].dist<pq.a[smallest].dist){
smallest=left;
}
if(right<pq.size&&pq.a[right].dist<pq.a[smallest].dist){
smallest=right;
}
if(smallest!=index){
swap(&pq.a[smallest],&pq.a[index]);
min_heapify(smallest);
}
}
void insert_pq(int x,int y,int dist)
{
int i;
for(i=0;i<pq.size;i++){
if(pq.a[i].x==x&&pq.a[i].y==y){
return;
}
}
pq.a[pq.size].x=x;
pq.a[pq.size].y=y;
pq.a[pq.size].dist=dist;
pq.size++;
int index=pq.size-1;
while(index>0&&pq.a[index].dist<pq.a[(index-1)/2].dist){
swap(&pq.a[index],&pq.a[(index-1)/2]);
index=(index-1)/2;
}
}
struct pq_node extract_min()
{
if(pq.size==0){
printf("Priority queue is empty.\n");
}
struct pq_node min=pq.a[0];
pq.a[0]=pq.a[pq.size-1];
pq.size--;
min_heapify(0);
return min;
}
int is_in_pq(int x,int y)
{
int i;
for(i=0;i<pq.size;i++){
if(pq.a[i].x==x&&pq.a[i].y==y){
return 1;
}
}
return 0;
}
int dijkstra(char grid[MAX][MAX],int start_x,int start_y,int end_x,int end_y,int r,int c)
{
init_pq();
int dist[r][c];
for(int i=0;i<r;i++){
for(int j=0;j<c;j++){
dist[i][j]=INF;
}
}
dist[start_x][start_y]=0;
insert_pq(start_x,start_y,0);
while(pq.size!=0){
struct pq_node p=extract_min();
int x=p.x;
int y=p.y;
if(x==end_x&&y==end_y){
return dist[x][y];
}
for(int i=0;i<4;i++){
int new_x=x+dx[i];
int new_y=y+dy[i];
if(new_x>=0&&new_x<r&&new_y>=0&&new_y<c&&grid[new_x][new_y]!=WALL&&!is_in_pq(new_x,new_y)){
int new_dist=dist[x][y]+1;
if(new_dist<dist[new_x][new_y])
insert_pq(new_x,new_y,new_dist);
dist[new_x][new_y]=new_dist;
}
}
}
return INF;
}
int main()
{
char grid[MAX][MAX]={
{'O','O','O','O','O','O','O','O','O','O'},{'O','O','O','O','O','O','O','O','O','O'},{'O','O','O','O','O','O','O','O','O','O'},
{'O','O','O','O','O','O','O','O','O','O'},{'O','O','O','O','O','O','O','O','O','O'},{'O','O','O','O','O','O','O','O','O','O'},{'O','O','O','O','O','O','O','O','O','O'},{'O','O','O','O','O','O','O','O','O','O'},{'O','O','O','O','O','O','O','O','O','O'},
{'O','O','O','O','O','O','O','O','O','O'}
};
int r=10,c=10;
int start_x=0,start_y=0,end_x=9,end_y=9;
int dist=dijkstra(grid,start_x,start_y,end_x,end_y,r,c);
if(dist!=INF){
printf("The shortest path from (%d,%d) to (%d,%d) is: %d\n",start_x,start_y,end_x,end_y,dist);
}
else{
printf("There is no path from (%d,%d) to (%d,%d).\n",start_x,start_y,end_x,end_y);
}
return 0;
}