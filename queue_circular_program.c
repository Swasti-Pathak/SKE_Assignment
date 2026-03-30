#include <stdio.h>

#define QUEUE_CAPACITY 100

typedef struct {
    int values[QUEUE_CAPACITY];
    int front;
    int rear;
    int count;
} CircularQueue;

void circular_queue_init(CircularQueue *queue) {
    queue->front = 0;
    queue->rear = 0;
    queue->count = 0;
}

// circular queue: enqueue
int circular_enqueue(CircularQueue *queue, int value) {
    if (queue->count == QUEUE_CAPACITY) return 0;
    queue->values[queue->rear] = value;
    queue->rear = (queue->rear + 1) % QUEUE_CAPACITY;
    ++queue->count;
    return 1;
}

// circular queue: dequeue
int circular_dequeue(CircularQueue *queue, int *value) {
    if (queue->count == 0) return 0;
    *value = queue->values[queue->front];
    queue->front = (queue->front + 1) % QUEUE_CAPACITY;
    --queue->count;
    return 1;
}

// circular queue: display
void circular_queue_display(const CircularQueue *queue) {
    int i;
    if (queue->count == 0) {
        printf("Queue is empty\n");
        return;
    }
    for (i = 0; i < queue->count; ++i) {
        int index = (queue->front + i) % QUEUE_CAPACITY;
        printf("%d ", queue->values[index]);
    }
    printf("\n");
}

int main(void) {
    CircularQueue queue;
    int choice = -1;
    int value;
    circular_queue_init(&queue);
    while (choice != 0) {
        printf("\n1.Enqueue 2.Dequeue 3.Display 0.Exit\nChoose: ");
        if (scanf("%d", &choice) != 1) return 0;
        if (choice == 1) {
            printf("value: ");
            scanf("%d", &value);
            if (!circular_enqueue(&queue, value)) printf("Overflow\n");
        } else if (choice == 2) {
            if (circular_dequeue(&queue, &value)) printf("Dequeued %d\n", value);
            else printf("Underflow\n");
        } else if (choice == 3) circular_queue_display(&queue);
    }
    return 0;
}

/*
Sample Output:
1.Enqueue 2.Dequeue 3.Display 0.Exit
Choose: 1
value: 11

1.Enqueue 2.Dequeue 3.Display 0.Exit
Choose: 1
value: 12

1.Enqueue 2.Dequeue 3.Display 0.Exit
Choose: 3
11 12

1.Enqueue 2.Dequeue 3.Display 0.Exit
Choose: 2
Dequeued 11
*/
