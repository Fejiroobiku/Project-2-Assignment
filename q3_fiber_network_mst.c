/**
 * File: q3_fiber_network_mst.c
 * Desc: Fiber-optic network MST using Kruskal's Algorithm
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_HUBS 10
#define MAX_EDGES 45  // maximum possible edges for 10 hubs

/**
 * struct Edge - fiber-optic connection between hubs
 * @hubA: first hub
 * @hubB: second hub  
 * @cost: installation cost in millions of dollars
 */
typedef struct Edge {
    int hubA, hubB, cost;
} Edge;

/**
 * struct Graph - telecommunications network
 * @numHubs: number of smart city hubs
 * @numEdges: number of possible fiber connections
 * @edges: array of all possible connections
 */
typedef struct Graph {
    int numHubs;
    int numEdges;
    Edge edges[MAX_EDGES];
} Graph;

int parent[MAX_HUBS];
int totalEdgesInMST = 0;

/* Function prototypes */
int find(int hub);
void unionSet(int hubA, int hubB);
int compareEdges(const void *a, const void *b);
void kruskalMST(Graph *network);
void printAdjacencyMatrix(int matrix[][MAX_HUBS], int hubs);
void printGraph(Graph *network);

/**
 * find - finds root of a hub (with path compression)
 */
int find(int hub) {
    if (parent[hub] != hub)
        parent[hub] = find(parent[hub]);  // path compression
    return parent[hub];
}

/**
 * unionSet - unites two sets (union by rank simplified)
 */
void unionSet(int hubA, int hubB) {
    int rootA = find(hubA);
    int rootB = find(hubB);
    parent[rootA] = rootB;
}

/**
 * compareEdges - comparator for sorting edges by cost
 */
int compareEdges(const void *a, const void *b) {
    Edge *edgeA = (Edge *)a;
    Edge *edgeB = (Edge *)b;
    return edgeA->cost - edgeB->cost;
}

/**
 * printAdjacencyMatrix - displays the network cost matrix
 */
void printAdjacencyMatrix(int matrix[][MAX_HUBS], int hubs) {
    printf("ADJACENCY MATRIX (Cost in millions of dollars):\n\n");
    printf("Hub\\Hub");
    for (int i = 0; i < hubs; i++) {
        printf("\tH%d", i);
    }
    printf("\n");
    
    for (int i = 0; i < hubs; i++) {
        printf("H%d", i);
        for (int j = 0; j < hubs; j++) {
            printf("\t%d", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\nNote: 0 = No direct connection\n");
}

/**
 * printGraph - displays all possible connections
 */
void printGraph(Graph *network) {
    printf("ALL POSSIBLE FIBER-OPTIC CONNECTIONS:\n");
    printf("Edge\tHubs\tCost (Millions $)\n");
    printf("--------------------------------\n");
    
    for (int i = 0; i < network->numEdges; i++) {
        printf("%d\tH%d-H%d\t%d\n", 
               i, 
               network->edges[i].hubA, 
               network->edges[i].hubB, 
               network->edges[i].cost);
    }
    printf("\n");
}

/**
 * kruskalMST - finds Minimum Spanning Tree using Kruskal's algorithm
 */
void kruskalMST(Graph *network) {
    int totalCost = 0;
    totalEdgesInMST = 0;
    
    // Initialize parent array for union-find
    for (int i = 0; i < network->numHubs; i++) {
        parent[i] = i;
    }
    
    // Sort edges by cost (ascending order)
    qsort(network->edges, network->numEdges, sizeof(Edge), compareEdges);
    
    printf("KRUSKAL'S ALGORITHM STEPS:\n");
    printf("Step\tEdge\tCost\tAction\n");
    printf("--------------------------------\n");
    
    int step = 1;
    for (int i = 0; i < network->numEdges; i++) {
        int rootA = find(network->edges[i].hubA);
        int rootB = find(network->edges[i].hubB);
        
        if (rootA != rootB) {
            // Add edge to MST (no cycle formed)
            unionSet(network->edges[i].hubA, network->edges[i].hubB);
            totalCost += network->edges[i].cost;
            totalEdgesInMST++;
            
            printf("%d\tH%d-H%d\t%d\tADDED (No cycle)\n", 
                   step++, 
                   network->edges[i].hubA,
                   network->edges[i].hubB,
                   network->edges[i].cost);
            
            // Stop when we have enough edges (V-1 edges for MST)
            if (totalEdgesInMST == network->numHubs - 1)
                break;
        } else {
            printf("%d\tH%d-H%d\t%d\tSKIPPED (Creates cycle)\n", 
                   step++, 
                   network->edges[i].hubA,
                   network->edges[i].hubB,
                   network->edges[i].cost);
        }
    }
    
    printf("\nMINIMUM SPANNING TREE RESULT:\n");
    printf("Selected fiber-optic links:\n");
    
    // Reset and track MST edges
    int mstCount = 0;
    for (int i = 0; i < network->numEdges && mstCount < network->numHubs - 1; i++) {
        // Re-check which edges are in MST
        for (int j = 0; j < network->numHubs; j++) parent[j] = j;
        
        int inMST = 1;
        for (int j = 0; j < network->numEdges; j++) {
            if (j == i) continue;
            if (find(network->edges[j].hubA) != find(network->edges[j].hubB)) {
                unionSet(network->edges[j].hubA, network->edges[j].hubB);
            }
        }
        
        if (find(network->edges[i].hubA) == find(network->edges[i].hubB)) {
            printf("  %d. Hub %d -- Hub %d \t(cost: %d million)\n",
                   ++mstCount,
                   network->edges[i].hubA,
                   network->edges[i].hubB,
                   network->edges[i].cost);
        }
    }
    
    printf("\nTOTAL INSTALLATION COST: %d million dollars\n", totalCost);
}

int main(void) {
    // Example: 6 smart city hubs network
    // Let's assume this adjacency matrix (based on typical telecom networks)
    // H0-H5 represent 6 hubs
    
    int hubs = 6;
    int adjacencyMatrix[MAX_HUBS][MAX_HUBS] = {
        // H0  H1  H2  H3  H4  H5
        {  0,  4,  2,  0,  0,  0 },  // H0
        {  4,  0,  1,  5,  0,  0 },  // H1
        {  2,  1,  0,  8, 10,  0 },  // H2
        {  0,  5,  8,  0,  2,  3 },  // H3
        {  0,  0, 10,  2,  0,  6 },  // H4
        {  0,  0,  0,  3,  6,  0 }   // H5
    };
    
    printf("=== FIBER-OPTIC BACKBONE NETWORK DEPLOYMENT ===\n\n");
    printf("Smart City Hubs: H0, H1, H2, H3, H4, H5\n\n");
    
    // Create graph from adjacency matrix
    Graph network;
    network.numHubs = hubs;
    network.numEdges = 0;
    
    // Convert adjacency matrix to edge list (only upper triangle)
    for (int i = 0; i < hubs; i++) {
        for (int j = i + 1; j < hubs; j++) {
            if (adjacencyMatrix[i][j] > 0) {
                network.edges[network.numEdges].hubA = i;
                network.edges[network.numEdges].hubB = j;
                network.edges[network.numEdges].cost = adjacencyMatrix[i][j];
                network.numEdges++;
            }
        }
    }
    
    // Display adjacency matrix
    printAdjacencyMatrix(adjacencyMatrix, hubs);
    printf("\n");
    
    // Display all connections
    printGraph(&network);
    printf("\n");
    
    // Find MST using Kruskal's algorithm
    kruskalMST(&network);
    
    printf("\n=== NETWORK DESIGN COMPLETE ===\n");
    printf("All hubs are connected with minimum fiber cost.\n");
    printf("Cycle-free network ensures efficient routing.\n");
    
    return 0;
}