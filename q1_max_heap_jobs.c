/**
 * File: q1_max_heap_jobs.c
 * Desc: Max-Heap job scheduler implementation
 */

#include <stdio.h>

#define MAX 50

/**
 * struct job - heap node
 * @id: job identifier
 * @priority: priority value
 */
typedef struct job
{
	char id;
	int priority;
} job_t;

/* Function prototypes */
void swap(job_t *a, job_t *b);
void heapify_down(job_t heap[], int size, int i);
void heapify_up(job_t heap[], int i);
void build_heap(job_t heap[], int size);
void insert(job_t heap[], int *size, job_t val);
void delete_root(job_t heap[], int *size);
void delete_job_by_priority(job_t heap[], int *size, int priority);
int find_job_index(job_t heap[], int size, int priority);
void print_heap_tree(job_t heap[], int size);
void print_heap_array(job_t heap[], int size);
void print_heap_details(job_t heap[], int size);

/**
 * swap - swaps two nodes
 */
void swap(job_t *a, job_t *b)
{
	job_t t = *a;
	*a = *b;
	*b = t;
}

/**
 * heapify_down - restores heap property downwards
 */
void heapify_down(job_t heap[], int size, int i)
{
	int largest = i;
	int l = 2 * i + 1;
	int r = 2 * i + 2;

	if (l < size && heap[l].priority > heap[largest].priority)
		largest = l;
	if (r < size && heap[r].priority > heap[largest].priority)
		largest = r;

	if (largest != i)
	{
		swap(&heap[i], &heap[largest]);
		heapify_down(heap, size, largest);
	}
}

/**
 * heapify_up - restores heap property upwards
 */
void heapify_up(job_t heap[], int i)
{
	int parent = (i - 1) / 2;

	while (i > 0 && heap[i].priority > heap[parent].priority)
	{
		swap(&heap[i], &heap[parent]);
		i = parent;
		parent = (i - 1) / 2;
	}
}

/**
 * build_heap - builds heap from array
 */
void build_heap(job_t heap[], int size)
{
	int i;

	for (i = size / 2 - 1; i >= 0; i--)
		heapify_down(heap, size, i);
}

/**
 * insert - inserts new job
 */
void insert(job_t heap[], int *size, job_t val)
{
	if (*size >= MAX)
	{
		printf("Heap is full!\n");
		return;
	}
	heap[*size] = val;
	(*size)++;
	heapify_up(heap, *size - 1);
}

/**
 * delete_root - removes highest priority job
 */
void delete_root(job_t heap[], int *size)
{
	if (*size <= 0)
	{
		printf("Heap is empty!\n");
		return;
	}
	heap[0] = heap[*size - 1];
	(*size)--;
	heapify_down(heap, *size, 0);
}

/**
 * find_job_index - finds index of job with given priority
 */
int find_job_index(job_t heap[], int size, int priority)
{
	for (int i = 0; i < size; i++)
	{
		if (heap[i].priority == priority)
			return i;
	}
	return -1;
}

/**
 * delete_job_by_priority - removes specific job by priority
 */
void delete_job_by_priority(job_t heap[], int *size, int priority)
{
	int index = find_job_index(heap, *size, priority);
	
	if (index == -1)
	{
		printf("Job with priority %d not found!\n", priority);
		return;
	}
	
	// Replace with last element
	heap[index] = heap[*size - 1];
	(*size)--;
	
	// Re-heapify
	if (index < *size)
	{
		heapify_down(heap, *size, index);
		// Also need to check upward
		if (index > 0 && heap[index].priority > heap[(index-1)/2].priority)
			heapify_up(heap, index);
	}
}

/**
 * print_heap_array - prints heap as array
 */
void print_heap_array(job_t heap[], int size)
{
	printf("[");
	for (int i = 0; i < size; i++)
	{
		printf(" %c:%d", heap[i].id, heap[i].priority);
		if (i < size - 1) printf(",");
	}
	printf(" ]\n");
}

/**
 * print_heap_tree - prints heap as tree structure
 */
void print_heap_tree(job_t heap[], int size)
{
	printf("Heap Tree Structure:\n");
	printf("Root: %c:%d\n", heap[0].id, heap[0].priority);
	
	for (int i = 0; i < size; i++)
	{
		int left = 2 * i + 1;
		int right = 2 * i + 2;
		
		if (left < size)
			printf("  %c:%d → Left child: %c:%d\n", 
				   heap[i].id, heap[i].priority,
				   heap[left].id, heap[left].priority);
		if (right < size)
			printf("  %c:%d → Right child: %c:%d\n",
				   heap[i].id, heap[i].priority,
				   heap[right].id, heap[right].priority);
	}
	printf("\n");
}

/**
 * print_heap_details - prints comprehensive heap info
 */
void print_heap_details(job_t heap[], int size)
{
	printf("Current Heap (size = %d):\n", size);
	printf("Array format: ");
	print_heap_array(heap, size);
	printf("\n");
}

/**
 * main - program entry
 */
int main(void)
{
	int p[] = {42, 17, 93, 28, 65, 81, 54, 60, 99, 73, 88};
	job_t heap[MAX];
	int size = 11;
	char id = 'A';
	
	printf("=== CLOUD COMPUTING JOB SCHEDULER ===\n\n");
	
	/* 1. Initialize jobs */
	printf("1. INITIAL JOBS:\n");
	for (int i = 0; i < size; i++)
	{
		heap[i].id = id++;
		heap[i].priority = p[i];
	}
	print_heap_details(heap, size);
	
	/* 2. Build Max-Heap */
	printf("2. BUILDING MAX-HEAP:\n");
	build_heap(heap, size);
	print_heap_details(heap, size);
	print_heap_tree(heap, size);
	
	/* 3. Insert urgent job (priority 100) */
	printf("3. INSERTING URGENT JOB (Priority: 100, ID: 'U'):\n");
	insert(heap, &size, (job_t){'U', 100});
	print_heap_details(heap, size);
	print_heap_tree(heap, size);
	
	/* 4. Remove the urgent job (aborted) */
	printf("4. REMOVING URGENT JOB (Priority: 100):\n");
	delete_job_by_priority(heap, &size, 100);
	print_heap_details(heap, size);
	print_heap_tree(heap, size);
	
	/* 5. Execute jobs in priority order (optional) */
	printf("5. EXECUTING JOBS IN PRIORITY ORDER:\n");
	printf("Executing: ");
	while (size > 0)
	{
		printf("%c:%d ", heap[0].id, heap[0].priority);
		delete_root(heap, &size);
	}
	printf("\n");
	
	return (0);
}