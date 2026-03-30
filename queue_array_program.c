#include <stdio.h>

#define QUEUE_CAPACITY 100

typedef struct {
    int values[QUEUE_CAPACITY];
    int front;
    int rear;
} ArrayQueue;

void array_queue_init(ArrayQueue *queue) {
    queue->front = 0;
    queue->rear = -1;
}

int array_queue_is_empty(const ArrayQueue *queue) {
    return queue->rear < queue->front;
}

// queue using array: enqueue
int array_enqueue(ArrayQueue *queue, int value) {
    if (queue->rear == QUEUE_CAPACITY - 1) return 0;
    queue->values[++queue->rear] = value;
    return 1;
}

// queue using array: dequeue
int array_dequeue(ArrayQueue *queue, int *value) {
    if (array_queue_is_empty(queue)) return 0;
    *value = queue->values[queue->front++];
    return 1;
}

// queue using array: display
void array_queue_display(const ArrayQueue *queue) {
    int i;
    if (array_queue_is_empty(queue)) {
        printf("Queue is empty\n");
        return;
    }
    for (i = queue->front; i <= queue->rear; ++i) printf("%d ", queue->values[i]);
    printf("\n");
}

int main(void) {
    ArrayQueue queue;
    int choice = -1;
    int value;
    array_queue_init(&queue);
    while (choice != 0) {
        printf("\n1.Enqueue 2.Dequeue 3.Display 0.Exit\nChoose: ");
        if (scanf("%d", &choice) != 1) return 0;
        if (choice == 1) {
            printf("value: ");
            scanf("%d", &value);
            if (!array_enqueue(&queue, value)) printf("Overflow\n");
        } else if (choice == 2) {
            if (array_dequeue(&queue, &value)) printf("Dequeued %d\n", value);
            else printf("Underflow\n");
        } else if (choice == 3) array_queue_display(&queue);
    }
    return 0;
}

/*
Sample Output:
1.Enqueue 2.Dequeue 3.Display 0.Exit
Choose: 1
value: 5

1.Enqueue 2.Dequeue 3.Display 0.Exit
Choose: 1
value: 8

1.Enqueue 2.Dequeue 3.Display 0.Exit
Choose: 3
5 8

1.Enqueue 2.Dequeue 3.Display 0.Exit
Choose: 2
Dequeued 5
*/
