/**
 * File: q4_bfs_workstations.c
 * Desc: Cyber incident investigation using BFS
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX_WORKSTATIONS 10

/**
 * struct Queue - for BFS traversal
 */
typedef struct Queue {
    int items[MAX_WORKSTATIONS];
    int front, rear;
} Queue;

/* Function prototypes */
Queue* createQueue();
int isEmpty(Queue* q);
void enqueue(Queue* q, int value);
int dequeue(Queue* q);
void bfsInvestigation(int graph[MAX_WORKSTATIONS][MAX_WORKSTATIONS], 
                     int start, 
                     int numWorkstations);

/**
 * createQueue - creates and initializes a queue
 */
Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = -1;
    q->rear = -1;
    return q;
}

/**
 * isEmpty - checks if queue is empty
 */
int isEmpty(Queue* q) {
    return (q->rear == -1);
}

/**
 * enqueue - adds an element to the queue
 */
void enqueue(Queue* q, int value) {
    if (q->rear == MAX_WORKSTATIONS - 1) {
        printf("Queue is full!\n");
        return;
    }
    if (q->front == -1) {
        q->front = 0;
    }
    q->rear++;
    q->items[q->rear] = value;
}

/**
 * dequeue - removes and returns front element
 */
int dequeue(Queue* q) {
    int item;
    if (isEmpty(q)) {
        return -1;
    }
    item = q->items[q->front];
    q->front++;
    if (q->front > q->rear) {
        q->front = q->rear = -1;
    }
    return item;
}

/**
 * bfsInvestigation - performs BFS from suspected workstation
 */
void bfsInvestigation(int graph[MAX_WORKSTATIONS][MAX_WORKSTATIONS], 
                     int start, 
                     int numWorkstations) {
    int visited[MAX_WORKSTATIONS] = {0};
    Queue* q = createQueue();
    int maxTransferTime = 0;
    int riskyWorkstation = -1;
    
    printf("\n=== BFS INVESTIGATION STARTING FROM WORKSTATION %d ===\n\n", start);
    
    // Mark starting node as visited and enqueue it
    visited[start] = 1;
    enqueue(q, start);
    
    printf("BFS Traversal Order:\n");
    
    while (!isEmpty(q)) {
        int current = dequeue(q);
        
        // Process current workstation
        if (current == start) {
            printf("-> Workstation %d (SUSPECTED BREACH POINT)\n", current);
        } else {
            printf("-> Workstation %d\n", current);
        }
        
        // Check all neighbors
        for (int neighbor = 0; neighbor < numWorkstations; neighbor++) {
            if (graph[current][neighbor] > 0 && !visited[neighbor]) {
                // This is a direct connection (one-hop neighbor)
                printf("   ├── Direct connection to Workstation %d ", neighbor);
                printf("(Transfer time: %d minutes)\n", graph[current][neighbor]);
                
                // Track highest data transfer time from starting node
                if (current == start && graph[start][neighbor] > maxTransferTime) {
                    maxTransferTime = graph[start][neighbor];
                    riskyWorkstation = neighbor;
                }
                
                // Mark as visited and enqueue for further exploration
                visited[neighbor] = 1;
                enqueue(q, neighbor);
            }
        }
    }
    
    free(q);
    
    printf("\n=== INVESTIGATION RESULTS ===\n\n");
    
    // List all direct connections from suspected workstation
    printf("DIRECTLY CONNECTED WORKSTATIONS (One-hop neighbors):\n");
    printf("----------------------------------------------------\n");
    int directCount = 0;
    for (int i = 0; i < numWorkstations; i++) {
        if (graph[start][i] > 0) {
            printf("Workstation %d: %d minutes transfer time\n", i, graph[start][i]);
            directCount++;
        }
    }
    
    if (directCount == 0) {
        printf("No direct connections found.\n");
    }
    
    printf("\nRISK ANALYSIS:\n");
    printf("--------------\n");
    if (riskyWorkstation != -1) {
        printf("Highest risk workstation: %d\n", riskyWorkstation);
        printf("Data transfer time: %d minutes\n", maxTransferTime);
        printf("\nRECOMMENDATION:\n");
        printf("Workstation %d had the longest communication session ", riskyWorkstation);
        printf("with the suspected breach point (%d minutes).\n", maxTransferTime);
        printf("This workstation should be prioritized for forensic analysis.\n");
    } else {
        printf("No direct connections found from suspected workstation.\n");
    }
}

int main(void) {
    // Communication graph: 5 workstations with data transfer times (minutes)
    int graph[MAX_WORKSTATIONS][MAX_WORKSTATIONS] = {
        // WS0  WS1  WS2  WS3  WS4
        {  0,  10,   0,   5,   0 },  // WS0
        { 10,   0,   3,   0,   0 },  // WS1  
        {  0,   3,   0,   8,   7 },  // WS2
        {  5,   0,   8,   0,   2 },  // WS3
        {  0,   0,   7,   2,   0 }   // WS4
    };
    
    int numWorkstations = 5;
    int suspectedWorkstation;
    
    printf("=== CYBER INCIDENT INVESTIGATION ===\n\n");
    printf("Workstation Network Configuration:\n");
    printf("----------------------------------\n");
    printf("Workstations: 0, 1, 2, 3, 4\n\n");
    
    printf("Communication Matrix (Transfer time in minutes):\n");
    printf("   ");
    for (int i = 0; i < numWorkstations; i++) {
        printf(" WS%d", i);
    }
    printf("\n");
    
    for (int i = 0; i < numWorkstations; i++) {
        printf("WS%d", i);
        for (int j = 0; j < numWorkstations; j++) {
            printf("%4d", graph[i][j]);
        }
        printf("\n");
    }
    
    printf("\nEnter suspected compromised workstation (0-4): ");
    scanf("%d", &suspectedWorkstation);
    
    if (suspectedWorkstation < 0 || suspectedWorkstation >= numWorkstations) {
        printf("Error: Invalid workstation number!\n");
        printf("Please enter a number between 0 and %d.\n", numWorkstations - 1);
        return 1;
    }
    
    bfsInvestigation(graph, suspectedWorkstation, numWorkstations);
    
    printf("\n=== INVESTIGATION COMPLETE ===\n");
    
    return 0;
}