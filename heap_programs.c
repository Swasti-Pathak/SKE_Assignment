#include <stdio.h>

#define HEAP_CAPACITY 1000

typedef struct {
    int values[HEAP_CAPACITY];
    int size;
} Heap;

// max heap: insert
void max_heap_insert(Heap *heap, int value) {
    int index = heap->size;
    heap->values[heap->size++] = value;
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap->values[parent] >= heap->values[index]) break;
        int temp = heap->values[parent];
        heap->values[parent] = heap->values[index];
        heap->values[index] = temp;
        index = parent;
    }
}

// max heap: delete root
int max_heap_extract(Heap *heap, int *value) {
    int index = 0;
    if (heap->size == 0) return 0;
    *value = heap->values[0];
    heap->values[0] = heap->values[--heap->size];
    while (1) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int largest = index;
        if (left < heap->size && heap->values[left] > heap->values[largest]) largest = left;
        if (right < heap->size && heap->values[right] > heap->values[largest]) largest = right;
        if (largest == index) break;
        int temp = heap->values[index];
        heap->values[index] = heap->values[largest];
        heap->values[largest] = temp;
        index = largest;
    }
    return 1;
}

// min heap: insert
void min_heap_insert(Heap *heap, int value) {
    int index = heap->size;
    heap->values[heap->size++] = value;
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap->values[parent] <= heap->values[index]) break;
        int temp = heap->values[parent];
        heap->values[parent] = heap->values[index];
        heap->values[index] = temp;
        index = parent;
    }
}

// min heap: delete root
int min_heap_extract(Heap *heap, int *value) {
    int index = 0;
    if (heap->size == 0) return 0;
    *value = heap->values[0];
    heap->values[0] = heap->values[--heap->size];
    while (1) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;
        if (left < heap->size && heap->values[left] < heap->values[smallest]) smallest = left;
        if (right < heap->size && heap->values[right] < heap->values[smallest]) smallest = right;
        if (smallest == index) break;
        int temp = heap->values[index];
        heap->values[index] = heap->values[smallest];
        heap->values[smallest] = temp;
        index = smallest;
    }
    return 1;
}

void print_heap(const Heap *heap) {
    int i;
    if (heap->size == 0) {
        printf("Heap is empty\n");
        return;
    }
    for (i = 0; i < heap->size; ++i)
        printf("%d ", heap->values[i]);
    printf("\n");
}

void heapify_down(int array[], int size, int index) {
    while (1) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int largest = index;
        if (left < size && array[left] > array[largest]) largest = left;
        if (right < size && array[right] > array[largest]) largest = right;
        if (largest == index) return;
        int temp = array[index];
        array[index] = array[largest];
        array[largest] = temp;
        index = largest;
    }
}

// heap sort
void heap_sort(int array[], int size) {
    int i;
    for (i = size / 2 - 1; i >= 0; --i) heapify_down(array, size, i);
    for (i = size - 1; i > 0; --i) {
        int temp = array[0];
        array[0] = array[i];
        array[i] = temp;
        heapify_down(array, i, 0);
    }
}

void run_max_heap(void) {
    Heap heap = {{0}, 0};
    int choice = -1;
    while (choice != 0) {
        int value;
        printf("\nMax Heap: 1.Insert 2.DeleteRoot 3.Display 0.Back\nChoose: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("value: ");
            scanf("%d", &value);
            if (heap.size < HEAP_CAPACITY) max_heap_insert(&heap, value);
            else printf("Heap full\n");
        } else if (choice == 2) {
            if (max_heap_extract(&heap, &value)) printf("Deleted root %d\n", value);
            else printf("Heap is empty\n");
        } else if (choice == 3)
            print_heap(&heap);
    }
}

void run_min_heap(void) {
    Heap heap = {{0}, 0};
    int choice = -1;
    while (choice != 0) {
        int value;
        printf("\nMin Heap: 1.Insert 2.DeleteRoot 3.Display 0.Back\nChoose: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("value: ");
            scanf("%d", &value);
            if (heap.size < HEAP_CAPACITY) min_heap_insert(&heap, value);
            else printf("Heap full\n");
        } else if (choice == 2) {
            if (min_heap_extract(&heap, &value)) printf("Deleted root %d\n", value);
            else printf("Heap is empty\n");
        } else if (choice == 3)
            print_heap(&heap);
    }
}

void run_heap_sort(void) {
    int array[HEAP_CAPACITY];
    int size;
    int i;
    printf("size: ");
    scanf("%d", &size);
    if (size < 0 || size > HEAP_CAPACITY) return;
    for (i = 0; i < size; ++i) scanf("%d", &array[i]);
    heap_sort(array, size);
    for (i = 0; i < size; ++i) printf("%d ", array[i]);
    printf("\n");
}

int main(void) {
    int choice = -1;
    while (choice != 0) {
        printf("\n1.MaxHeap 2.MinHeap 3.HeapSort 0.Exit\nChoose: ");
        if (scanf("%d", &choice) != 1) return 0;
        if (choice == 1) run_max_heap();
        else if (choice == 2) run_min_heap();
        else if (choice == 3) run_heap_sort();
    }
    return 0;
}

/*
Sample Output:
1.MaxHeap 2.MinHeap 3.HeapSort 0.Exit
Choose: 1

Max Heap: 1.Insert 2.DeleteRoot 3.Display 0.Back
Choose: 1
value: 40

Max Heap: 1.Insert 2.DeleteRoot 3.Display 0.Back
Choose: 1
value: 75

Max Heap: 1.Insert 2.DeleteRoot 3.Display 0.Back
Choose: 3
75 40

1.MaxHeap 2.MinHeap 3.HeapSort 0.Exit
Choose: 2

Min Heap: 1.Insert 2.DeleteRoot 3.Display 0.Back
Choose: 1
value: 12

Min Heap: 1.Insert 2.DeleteRoot 3.Display 0.Back
Choose: 3
12

1.MaxHeap 2.MinHeap 3.HeapSort 0.Exit
Choose: 3
size: 5
9 4 7 1 3
1 3 4 7 9
*/
