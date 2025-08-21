//Gemma-7B DATASET v1.0 Category: Network Topology Mapper ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PORTS 64
#define MAX_Switches 64

typedef struct Switch {
  int numSwitches;
  struct Switch** children;
  char name[32];
} Switch;

typedef struct Port {
  int numPorts;
  struct Port** children;
  char name[32];
} Port;

Switch** createSwitch(int numSwitches) {
  Switch** switches = (Switch**)malloc(sizeof(Switch*) * numSwitches);
  for (int i = 0; i < numSwitches; i++) {
    switches[i] = (Switch*)malloc(sizeof(Switch));
    switches[i]->numSwitches = 0;
    switches[i]->children = NULL;
    switches[i]->name[0] = '\0';
  }
  return switches;
}

Port** createPort(int numPorts) {
  Port** ports = (Port**)malloc(sizeof(Port*) * numPorts);
  for (int i = 0; i < numPorts; i++) {
    ports[i] = (Port*)malloc(sizeof(Port));
    ports[i]->numPorts = 0;
    ports[i]->children = NULL;
    ports[i]->name[0] = '\0';
  }
  return ports;
}

void connectSwitchToSwitch(Switch* switchA, Switch* switchB) {
  switchA->children = (Switch**)realloc(switchA->children, (switchA->numSwitches + 1) * sizeof(Switch*));
  switchA->children[switchA->numSwitches++] = switchB;
}

void connectPortToSwitch(Port* port, Switch* switchB) {
  port->children = (Port**)realloc(port->children, (port->numPorts + 1) * sizeof(Port*));
  port->children[port->numPorts++] = switchB;
}

void mapNetworkTopology(Switch* switchRoot) {
  printf("Network Topology Map:\n");
  printf("-----------------------\n");
  mapSwitch(switchRoot);
  printf("\n");
}

void mapSwitch(Switch* switchPtr) {
  printf("Switch: %s\n", switchPtr->name);
  printf("  Number of ports: %d\n", switchPtr->numSwitches);
  for (int i = 0; i < switchPtr->numSwitches; i++) {
    printf("  Port: %s\n", switchPtr->children[i]->name);
  }
  printf("\n");
}

int main() {
  Switch** switches = createSwitch(5);
  Port** ports = createPort(10);

  connectSwitchToSwitch(switches[0], switches[1]);
  connectSwitchToSwitch(switches[0], switches[2]);
  connectSwitchToSwitch(switches[1], switches[3]);
  connectSwitchToSwitch(switches[2], switches[4]);

  connectPortToSwitch(ports[0], switches[0]);
  connectPortToSwitch(ports[1], switches[0]);
  connectPortToSwitch(ports[2], switches[1]);
  connectPortToSwitch(ports[3], switches[1]);
  connectPortToSwitch(ports[4], switches[2]);
  connectPortToSwitch(ports[5], switches[2]);
  connectPortToSwitch(ports[6], switches[3]);
  connectPortToSwitch(ports[7], switches[3]);

  mapNetworkTopology(switches[0]);

  return 0;
}