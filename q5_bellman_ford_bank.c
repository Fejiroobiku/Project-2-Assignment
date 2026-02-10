/**
 * File: q5_bellman_ford_bank.c
 * Desc: Bank transaction risk assessment using Bellman-Ford
 */

#include <stdio.h>
#include <limits.h>
#include <string.h>

#define MAX_BRANCHES 10
#define MAX_EDGES 50

/**
 * struct Transaction - banking transaction channel
 * @source: source branch
 * @dest: destination branch  
 * @cost: transaction cost/risk factor
 */
typedef struct Transaction {
    int source;
    int dest;
    int cost;
} Transaction;

/**
 * struct PathInfo - for path reconstruction
 * @dist: minimum cost from source
 * @prev: previous branch in shortest path
 */
typedef struct PathInfo {
    int dist;
    int prev;
} PathInfo;

/* Function prototypes */
void initializePaths(PathInfo paths[], int branches, int source);
void printTransactionNetwork(Transaction edges[], int numEdges);
void printResults(PathInfo paths[], int branches, int source, 
                  Transaction edges[], int numEdges);
void reconstructPath(PathInfo paths[], int destination);

int main(void)
{
    // Banking transaction network
    Transaction edges[] = {
        {0, 1, 6},   // Branch A → B
        {0, 2, 7},   // Branch A → C
        {1, 2, 8},   // Branch B → C
        {1, 3, 5},   // Branch B → D
        {1, 4, -4},  // Branch B → E (negative cost for testing)
        {2, 3, -3},  // Branch C → D (negative cost)
        {3, 4, 9}    // Branch D → E
    };
    
    int numEdges = sizeof(edges) / sizeof(edges[0]);
    int branches = 5;  // Branches A-E (0-4)
    int sourceBranch = 0;  // Branch A is the central clearing branch
    
    PathInfo paths[MAX_BRANCHES];
    int hasNegativeCycle = 0;
    
    printf("=== BANK TRANSACTION RISK ASSESSMENT ===\n\n");
    printf("Central Clearing Branch: Branch A (Node 0)\n\n");
    
    // Display transaction network
    printTransactionNetwork(edges, numEdges);
    
    // Initialize distances
    initializePaths(paths, branches, sourceBranch);
    
    printf("\nBELLMAN-FORD ALGORITHM EXECUTION:\n");
    printf("=================================\n\n");
    
    // Relax edges (V-1) times
    for (int i = 0; i < branches - 1; i++)
    {
        printf("Iteration %d:\n", i + 1);
        int updated = 0;
        
        for (int j = 0; j < numEdges; j++)
        {
            int u = edges[j].source;
            int v = edges[j].dest;
            int weight = edges[j].cost;
            
            if (paths[u].dist != INT_MAX && 
                paths[u].dist + weight < paths[v].dist)
            {
                printf("  Updated: Branch %d → Branch %d ", u, v);
                printf("(cost: %d) ", weight);
                printf("[Total cost to %d: %d → %d]\n",
                       v, paths[v].dist, paths[u].dist + weight);
                
                paths[v].dist = paths[u].dist + weight;
                paths[v].prev = u;
                updated = 1;
            }
        }
        
        if (!updated)
        {
            printf("  No updates - distances converged\n");
            break;
        }
        printf("\n");
    }
    
    // Check for negative-weight cycles
    printf("Checking for negative-weight cycles...\n");
    for (int j = 0; j < numEdges; j++)
    {
        int u = edges[j].source;
        int v = edges[j].dest;
        int weight = edges[j].cost;
        
        if (paths[u].dist != INT_MAX && 
            paths[u].dist + weight < paths[v].dist)
        {
            printf("⚠️  NEGATIVE CYCLE DETECTED!\n");
            printf("   Edge: Branch %d → Branch %d (cost: %d)\n", 
                   u, v, weight);
            printf("   This indicates an exploitable transaction route!\n");
            hasNegativeCycle = 1;
            break;
        }
    }
    
    if (!hasNegativeCycle)
    {
        printf("✅ No negative-weight cycles detected.\n");
    }
    
    printf("\n");
    
    // Display final results
    printResults(paths, branches, sourceBranch, edges, numEdges);
    
    if (hasNegativeCycle)
    {
        printf("\n⚠️  RISK ALERT:\n");
        printf("   Negative cycle detected in transaction network.\n");
        printf("   This could indicate:\n");
        printf("   - Potentially exploitable arbitrage opportunities\n");
        printf("   - Unstable transaction pricing\n");
        printf("   - Possible fraud or system vulnerability\n");
    }
    
    printf("\n=== ANALYSIS COMPLETE ===\n");
    
    return 0;
}

/**
 * initializePaths - initializes distance and predecessor arrays
 */
void initializePaths(PathInfo paths[], int branches, int source)
{
    for (int i = 0; i < branches; i++)
    {
        paths[i].dist = INT_MAX;
        paths[i].prev = -1;
    }
    paths[source].dist = 0;
}

/**
 * printTransactionNetwork - displays all transaction channels
 */
void printTransactionNetwork(Transaction edges[], int numEdges)
{
    printf("TRANSACTION NETWORK (Cost/Risk Factors):\n");
    printf("========================================\n\n");
    
    printf("Channel\tSource\tDestination\tCost\n");
    printf("----------------------------------------\n");
    
    for (int i = 0; i < numEdges; i++)
    {
        printf("%d\tBranch %d\tBranch %d\t%d\n",
               i + 1, edges[i].source, edges[i].dest, edges[i].cost);
    }
    
    printf("\nBranch Mapping:\n");
    printf("  Branch 0 = A (Central Clearing Branch)\n");
    printf("  Branch 1 = B\n");
    printf("  Branch 2 = C\n");
    printf("  Branch 3 = D\n");
    printf("  Branch 4 = E\n");
}

/**
 * reconstructPath - prints the shortest path from source to destination
 */
void reconstructPath(PathInfo paths[], int destination)
{
    if (paths[destination].prev == -1)
    {
        printf("Branch %d", destination);
        return;
    }
    
    reconstructPath(paths, paths[destination].prev);
    printf(" → Branch %d", destination);
}

/**
 * printResults - displays minimum costs and paths
 */
void printResults(PathInfo paths[], int branches, int source, 
                  Transaction edges[], int numEdges)
{
    printf("MINIMUM CUMULATIVE TRANSACTION COSTS:\n");
    printf("=====================================\n\n");
    printf("Starting from Central Branch (Branch %d):\n\n", source);
    
    printf("Destination\tMin Cost\tShortest Path\n");
    printf("-------------------------------------------------\n");
    
    for (int i = 0; i < branches; i++)
    {
        if (i == source)
        {
            printf("Branch %d\t0\t\t(start)\n", i);
            continue;
        }
        
        if (paths[i].dist == INT_MAX)
        {
            printf("Branch %d\t∞\t\t(no transaction path)\n", i);
        }
        else
        {
            printf("Branch %d\t%d\t\t", i, paths[i].dist);
            
            if (paths[i].prev != -1)
            {
                // Reconstruct and print path
                int current = i;
                int path[MAX_BRANCHES];
                int pathLength = 0;
                
                // Backtrack to source
                while (current != -1)
                {
                    path[pathLength++] = current;
                    current = paths[current].prev;
                }
                
                // Print in reverse (source to destination)
                for (int j = pathLength - 1; j >= 0; j--)
                {
                    printf("Branch %d", path[j]);
                    if (j > 0) printf(" → ");
                }
            }
            printf("\n");
        }
    }
}