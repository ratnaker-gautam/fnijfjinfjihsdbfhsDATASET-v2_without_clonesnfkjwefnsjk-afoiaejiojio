//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

#define MAX_HOSTS 10
#define MAX_CONNECTIONS 20

int main()
{
  // Define a structure to represent a host.
  typedef struct Host
  {
    char name[MAX_HOSTS];
    int connections[MAX_CONNECTIONS];
  } Host;

  // Create an array of hosts.
  Host hosts[MAX_HOSTS];

  // Initialize the hosts.
  for (int i = 0; i < MAX_HOSTS; i++)
  {
    hosts[i].connections[0] = -1;
  }

  // Get the number of hosts and connections.
  int num_hosts, num_connections;
  printf("Enter the number of hosts: ");
  scanf("%d", &num_hosts);

  printf("Enter the number of connections: ");
  scanf("%d", &num_connections);

  // Create the connections.
  for (int i = 0; i < num_connections; i++)
  {
    char host1[MAX_HOSTS], host2[MAX_HOSTS];

    printf("Enter the host1 name: ");
    scanf("%s", host1);

    printf("Enter the host2 name: ");
    scanf("%s", host2);

    // Connect the hosts.
    for (int j = 0; j < MAX_HOSTS; j++)
    {
      if (strcmp(hosts[j].name, host1) == 0)
      {
        hosts[j].connections[0] = -2;
      }
    }

    for (int j = 0; j < MAX_HOSTS; j++)
    {
      if (strcmp(hosts[j].name, host2) == 0)
      {
        hosts[j].connections[0] = -2;
      }
    }
  }

  // Print the topology map.
  for (int i = 0; i < MAX_HOSTS; i++)
  {
    printf("%s: ", hosts[i].name);
    for (int j = 0; hosts[i].connections[j] != -1; j++)
    {
      printf("%s ", hosts[hosts[i].connections[j]].name);
    }
    printf("\n");
  }

  return 0;
}