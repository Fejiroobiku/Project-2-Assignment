/**
 * File: q2_airport_heap.c
 * Desc: Passenger priority queue using Max-Heap
 */

#include <stdio.h>
#include <string.h>

#define MAX 50

typedef struct passenger
{
    char name[20];
    int risk;
} passenger_t;

/* Function prototypes */
void swap(passenger_t *a, passenger_t *b);
void heapify_down(passenger_t h[], int n, int i);
void heapify_up(passenger_t h[], int i);
void build_max_heap(passenger_t h[], int n);
void insert(passenger_t h[], int *n, passenger_t p);
passenger_t extract_max(passenger_t h[], int *n);
int find_passenger_index(passenger_t h[], int n, int risk_score, const char *name);
void delete_passenger(passenger_t h[], int *n, int risk_score, const char *name);
void print_heap(passenger_t h[], int n);
void print_priority_queue(passenger_t h[], int n);

void swap(passenger_t *a, passenger_t *b)
{
    passenger_t t = *a;
    *a = *b;
    *b = t;
}

void heapify_down(passenger_t h[], int n, int i)
{
    int l = 2 * i + 1, r = 2 * i + 2, largest = i;

    if (l < n && h[l].risk > h[largest].risk)
        largest = l;
    if (r < n && h[r].risk > h[largest].risk)
        largest = r;

    if (largest != i)
    {
        swap(&h[i], &h[largest]);
        heapify_down(h, n, largest);
    }
}

void heapify_up(passenger_t h[], int i)
{
    while (i > 0 && h[i].risk > h[(i - 1) / 2].risk)
    {
        swap(&h[i], &h[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void build_max_heap(passenger_t h[], int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify_down(h, n, i);
}

void insert(passenger_t h[], int *n, passenger_t p)
{
    if (*n >= MAX)
    {
        printf("Heap is full!\n");
        return;
    }
    h[*n] = p;
    (*n)++;
    heapify_up(h, *n - 1);
}

passenger_t extract_max(passenger_t h[], int *n)
{
    if (*n <= 0)
    {
        passenger_t empty = {"", -1};
        return empty;
    }
    
    passenger_t root = h[0];
    h[0] = h[*n - 1];
    (*n)--;
    heapify_down(h, *n, 0);
    
    return root;
}

int find_passenger_index(passenger_t h[], int n, int risk_score, const char *name)
{
    for (int i = 0; i < n; i++)
    {
        if (h[i].risk == risk_score && strcmp(h[i].name, name) == 0)
            return i;
    }
    return -1;
}

void delete_passenger(passenger_t h[], int *n, int risk_score, const char *name)
{
    int index = find_passenger_index(h, *n, risk_score, name);
    
    if (index == -1)
    {
        printf("Passenger %s with risk %d not found!\n", name, risk_score);
        return;
    }
    
    // Replace with last element
    h[index] = h[*n - 1];
    (*n)--;
    
    // Re-heapify
    if (index < *n)
    {
        heapify_down(h, *n, index);
        // Also check upward if needed
        if (index > 0 && h[index].risk > h[(index-1)/2].risk)
            heapify_up(h, index);
    }
}

void print_heap(passenger_t h[], int n)
{
    printf("Current Max-Heap (size = %d):\n", n);
    printf("Index\tPassenger\tRisk Score\n");
    printf("--------------------------------\n");
    
    for (int i = 0; i < n; i++)
    {
        printf("%d\t%s\t\t%d\n", i, h[i].name, h[i].risk);
    }
    printf("\n");
}

void print_priority_queue(passenger_t h[], int n)
{
    printf("Priority Queue (extraction order):\n");
    printf("Rank\tPassenger\tRisk Score\n");
    printf("--------------------------------\n");
    
    // Create a copy to avoid modifying original heap
    passenger_t temp[MAX];
    int temp_size = n;
    
    for (int i = 0; i < n; i++)
        temp[i] = h[i];
    
    // Build heap from copy
    build_max_heap(temp, temp_size);
    
    // Extract in order
    int rank = 1;
    while (temp_size > 0)
    {
        passenger_t p = extract_max(temp, &temp_size);
        printf("%d\t%s\t\t%d\n", rank++, p.name, p.risk);
    }
    printf("\n");
}

int main(void)
{
    passenger_t heap[MAX] = {
        {"Alice", 40}, {"Brian", 60}, {"Chen", 75},
        {"Fatima", 30}, {"Noah", 85}, {"Sofia", 50}
    };
    int n = 6;
    
    printf("=== AIRPORT SECURITY PRIORITY QUEUE ===\n\n");
    
    /* 1. Build Max-Heap from initial passengers */
    printf("1. INITIAL PASSENGERS:\n");
    print_heap(heap, n);
    
    printf("2. BUILDING MAX-HEAP:\n");
    build_max_heap(heap, n);
    print_heap(heap, n);
    
    /* 2. Extract priority queue (screening order) */
    printf("3. EXTRACTING PRIORITY QUEUE (SCREENING ORDER):\n");
    print_priority_queue(heap, n);
    
    /* 3. Insert new passenger with risk 98 */
    printf("4. INSERTING NEW PASSENGER (Risk: 98, Name: 'David'):\n");
    insert(heap, &n, (passenger_t){"David", 98});
    print_heap(heap, n);
    
    /* 4. Remove the passenger with risk 98 */
    printf("5. REMOVING PASSENGER (Risk: 98, Name: 'David'):\n");
    delete_passenger(heap, &n, 98, "David");
    print_heap(heap, n);
    
    /* 5. Show final screening order */
    printf("6. FINAL SCREENING ORDER AFTER ALL OPERATIONS:\n");
    print_priority_queue(heap, n);
    
    return 0;
}