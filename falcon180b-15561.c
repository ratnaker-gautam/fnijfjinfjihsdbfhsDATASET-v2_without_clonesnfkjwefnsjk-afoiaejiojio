//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: realistic
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<string.h>

#define MAX_COMPONENTS 1000
#define MAX_NODES 2000
#define MAX_LINKS 5000

//node structure
typedef struct node{
    int number;
    double voltage;
    int component[2];
}NODE;

//component structure
typedef struct component{
    char name[20];
    int type;
    int node1;
    int node2;
    double value;
}COMPONENT;

//link structure
typedef struct link{
    int node1;
    int node2;
    double conductance;
}LINK;

//main function
int main(){

    //initialize components, nodes and links
    COMPONENT component[MAX_COMPONENTS];
    NODE node[MAX_NODES];
    LINK link[MAX_LINKS];

    //initialize component 1
    strcpy(component[0].name,"resistor");
    component[0].type=1;
    component[0].node1=1;
    component[0].node2=2;
    component[0].value=100.0;

    //initialize component 2
    strcpy(component[1].name,"capacitor");
    component[1].type=2;
    component[1].node1=1;
    component[1].node2=2;
    component[1].value=1e-6;

    //initialize nodes
    node[0].number=1;
    node[0].voltage=0.0;
    node[0].component[0]=0;
    node[0].component[1]=1;

    node[1].number=2;
    node[1].voltage=0.0;
    node[1].component[0]=1;
    node[1].component[1]=2;

    //initialize links
    link[0].node1=1;
    link[0].node2=2;
    link[0].conductance=1.0/component[0].value;

    //simulate circuit
    int i=0;
    double dt=0.001;
    while(i<10000){
        for(int j=0;j<MAX_NODES;j++){
            double sum=0.0;
            int k=0;
            while(k<MAX_LINKS && link[k].node1==j){
                sum+=link[k].conductance*(node[link[k].node2].voltage-node[j].voltage);
                k++;
            }
            node[j].voltage+=(sum)*dt;
        }
        i++;
    }

    //print results
    printf("Node 1 voltage: %f\n",node[0].voltage);
    printf("Node 2 voltage: %f\n",node[1].voltage);

    return 0;
}