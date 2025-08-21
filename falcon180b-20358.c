//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: happy
#include<stdio.h>
#include<stdlib.h>

int main(){
    int choice;
    printf("Welcome to the Happy Subnet Calculator!\n");
    printf("Please choose an option:\n");
    printf("1. Calculate subnet mask\n");
    printf("2. Calculate number of hosts\n");
    printf("3. Calculate number of subnets\n");
    scanf("%d",&choice);
    switch(choice){
        case 1:{
            int ip[4],subnet[4];
            printf("Enter the IP address: ");
            scanf("%d.%d.%d.%d",&ip[0],&ip[1],&ip[2],&ip[3]);
            printf("Enter the subnet mask: ");
            scanf("%d.%d.%d.%d",&subnet[0],&subnet[1],&subnet[2],&subnet[3]);
            int i;
            for(i=0;i<4;i++){
                if(subnet[i]==255){
                    printf("The subnet mask is %d.%d.%d.%d\n",ip[0],ip[1],ip[2],ip[3]);
                    break;
                }
            }
            if(i==4){
                printf("Invalid subnet mask\n");
            }
            break;
        }
        case 2:{
            int ip[4],subnet[4];
            printf("Enter the IP address: ");
            scanf("%d.%d.%d.%d",&ip[0],&ip[1],&ip[2],&ip[3]);
            printf("Enter the subnet mask: ");
            scanf("%d.%d.%d.%d",&subnet[0],&subnet[1],&subnet[2],&subnet[3]);
            int hosts=pow(2,8-atoi(subnet[3]));
            printf("The number of hosts is %d\n",hosts);
            break;
        }
        case 3:{
            int ip[4],subnet[4];
            printf("Enter the IP address: ");
            scanf("%d.%d.%d.%d",&ip[0],&ip[1],&ip[2],&ip[3]);
            printf("Enter the subnet mask: ");
            scanf("%d.%d.%d.%d",&subnet[0],&subnet[1],&subnet[2],&subnet[3]);
            int subnets=pow(2,atoi(subnet[3])-1);
            printf("The number of subnets is %d\n",subnets);
            break;
        }
        default:{
            printf("Invalid choice\n");
        }
    }
    return 0;
}