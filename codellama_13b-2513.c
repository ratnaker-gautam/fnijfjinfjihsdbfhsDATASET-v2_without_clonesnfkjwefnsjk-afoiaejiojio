//Code Llama-13B DATASET v1.0 Category: Network Topology Mapper ; Style: authentic
#include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    #define MAX_NODES 100
    #define MAX_LINKS 1000

    typedef struct {
        int node_id;
        char node_name[20];
        int num_links;
        int link_ids[MAX_LINKS];
    } node_t;

    typedef struct {
        int link_id;
        char link_name[20];
        int source_node_id;
        int target_node_id;
    } link_t;

    int main() {
        int num_nodes = 0;
        int num_links = 0;
        node_t nodes[MAX_NODES];
        link_t links[MAX_LINKS];

        // Initialize nodes and links
        for (int i = 0; i < MAX_NODES; i++) {
            nodes[i].node_id = i;
            strcpy(nodes[i].node_name, "Node ");
            nodes[i].num_links = 0;
        }
        for (int i = 0; i < MAX_LINKS; i++) {
            links[i].link_id = i;
            strcpy(links[i].link_name, "Link ");
            links[i].source_node_id = -1;
            links[i].target_node_id = -1;
        }

        // Create a new node
        node_t new_node;
        new_node.node_id = num_nodes;
        strcpy(new_node.node_name, "New Node");
        new_node.num_links = 0;
        nodes[num_nodes++] = new_node;

        // Create a new link between two nodes
        link_t new_link;
        new_link.link_id = num_links;
        strcpy(new_link.link_name, "New Link");
        new_link.source_node_id = 0;
        new_link.target_node_id = 1;
        links[num_links++] = new_link;

        // Update the links of the nodes
        nodes[0].num_links++;
        nodes[0].link_ids[nodes[0].num_links - 1] = num_links - 1;
        nodes[1].num_links++;
        nodes[1].link_ids[nodes[1].num_links - 1] = num_links - 1;

        // Print the nodes and links
        printf("Nodes:\n");
        for (int i = 0; i < num_nodes; i++) {
            printf("  %d: %s\n", nodes[i].node_id, nodes[i].node_name);
            for (int j = 0; j < nodes[i].num_links; j++) {
                printf("    Link %d: %s\n", nodes[i].link_ids[j], links[nodes[i].link_ids[j]].link_name);
            }
        }

        return 0;
    }