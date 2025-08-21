//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: protected
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX 1000 // maximum number of hosts

struct host
{
    char name[20];
    int ip[4];
    int mask[4];
    int gateway[4];
};

void main()
{
    int i,j,k,n,count=0;
    char choice;
    struct host hosts[MAX];

    printf("Enter the number of hosts (max %d): ",MAX);
    scanf("%d",&n);

    for(i=0;i<n;i++)
    {
        printf("\nEnter the details for host %d:\n",i+1);
        printf("Enter the name of the host: ");
        scanf("%s",hosts[i].name);

        printf("Enter the IP address of the host: ");
        for(j=0;j<4;j++)
        {
            scanf("%d",&hosts[i].ip[j]);
        }

        printf("Enter the subnet mask of the host: ");
        for(j=0;j<4;j++)
        {
            scanf("%d",&hosts[i].mask[j]);
        }

        printf("Enter the default gateway of the host: ");
        for(j=0;j<4;j++)
        {
            scanf("%d",&hosts[i].gateway[j]);
        }

        printf("Do you want to add another host? (y/n): ");
        scanf(" %c",&choice);
        if(choice=='n')
        {
            break;
        }
    }

    printf("\nThe details of the hosts are:\n");

    for(i=0;i<n;i++)
    {
        printf("\nHost %d:\n",i+1);
        printf("Name: %s\n",hosts[i].name);
        printf("IP address: %d.%d.%d.%d\n",hosts[i].ip[0],hosts[i].ip[1],hosts[i].ip[2],hosts[i].ip[3]);
        printf("Subnet mask: %d.%d.%d.%d\n",hosts[i].mask[0],hosts[i].mask[1],hosts[i].mask[2],hosts[i].mask[3]);
        printf("Default gateway: %d.%d.%d.%d\n",hosts[i].gateway[0],hosts[i].gateway[1],hosts[i].gateway[2],hosts[i].gateway[3]);
        printf("\n");
    }

    return 0;
}