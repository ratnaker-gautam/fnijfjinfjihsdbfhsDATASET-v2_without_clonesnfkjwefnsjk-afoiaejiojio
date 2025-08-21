//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#define GRAPHSIZE 5
#define NODECOUNT 1000
#define NODEBIT 20
#define n2l(n) (n)>>(NODEBIT*2)
#define n2m(n) (n)>>(NODEBIT)
#define n2r(n) (n)&NODEBIT
#define l2r(l,n) ((n)|=(l)<<(NODEBIT*2))
#define m2r(l,n) ((n)|=(l)<<NODEBIT)
#define r2l(r,n) (n)=((n)^(r)>>(NODEBIT*2))

int nodes[NODECOUNT],nodes_left[NODECOUNT]={0},edges[NODECOUNT*NODECOUNT/NODEBIT]={0};
void connect(int a,int b) {
	int aa=n2l(a),bb=n2m(a),cc=n2r(a),dd=n2l(b),ee=n2m(b),ff=n2r(b);
	m2r(aa,edges[bb*NODECOUNT+dd]);
	l2r(cc,edges[bb*NODECOUNT+ee]);
	r2l(ff,edges[bb*NODECOUNT+dd]);
}
int available(int a,int color) {
	int aa=n2l(a),bb=n2m(a),cc=n2r(a);
	return !(edges[bb*NODECOUNT+aa]&(1<<color))&&!(edges[bb*NODECOUNT+bb]&(1<<color))&&!(edges[bb*NODECOUNT+cc]&(1<<color));
}
int color_graph(int a) {
	int aa=n2l(a),bb=n2m(a),cc=n2r(a);
	for(int i=0; i<1<<NODECOUNT; i++) {
		int j=i;
		int color=0,ok=1;
		while(j) {
			j&=(j-1);
			color++;
			if(!available(a,color)) {
				ok=0;
				break;
			}
		}
		if(ok) {
			edges[bb*NODECOUNT+aa]|=(1<<color);
			edges[bb*NODECOUNT+bb]|=(1<<color);
			edges[bb*NODECOUNT+cc]|=(1<<color);
			return 1;
		}
	}
}
int main() {
	nodes_left[0]=NODECOUNT;
	for(int i=0; i<NODECOUNT; i++) for(int j=i+1; j<NODECOUNT; j++) connect(i,j);
	nodes[0]=0;
	for(int i=1; i<NODECOUNT; i++) {
		for(int j=0; j<i; j++) if(nodes[j]!=nodes[i-1]&&nodes_left[j]>0&&color_graph(i)) {
			nodes[i]=nodes[j];
			nodes_left[j]--;
			break;
		}
		if(nodes[i]==nodes[i-1]) nodes[i]=i,nodes_left[i]=NODECOUNT-i;
		nodes_left[nodes[i]]--;
	}
	for(int i=0; i<NODECOUNT; i++) printf("%d\n",nodes[i]);
	return 0;
}