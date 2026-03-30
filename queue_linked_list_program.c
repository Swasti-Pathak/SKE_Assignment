#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

typedef struct {
    Node *front;
    Node *rear;
} LinkedQueue;

void linked_queue_init(LinkedQueue *queue) {
    queue->front = NULL;
    queue->rear = NULL;
}

// queue using linked list: enqueue
int linked_enqueue(LinkedQueue *queue, int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL) return 0;
    node->value = value;
    node->next = NULL;
    if (queue->rear == NULL) {
        queue->front = node;
        queue->rear = node;
    } else {
        queue->rear->next = node;
        queue->rear = node;
    }
    return 1;
}

// queue using linked list: dequeue
int linked_dequeue(LinkedQueue *queue, int *value) {
    Node *temp;
    if (queue->front == NULL) return 0;
    temp = queue->front;
    *value = temp->value;
    queue->front = temp->next;
    if (queue->front == NULL) queue->rear = NULL;
    free(temp);
    return 1;
}

// queue using linked list: display
void linked_queue_display(const LinkedQueue *queue) {
    Node *node = queue->front;
    if (node == NULL) {
        printf("Queue is empty\n");
        return;
    }
    while (node != NULL) {
        printf("%d ", node->value);
        node = node->next;
    }
    printf("\n");
}

void linked_queue_clear(LinkedQueue *queue) {
    int value;
    while (linked_dequeue(queue, &value)) {}
}

int main(void) {
    LinkedQueue queue;
    int choice = -1;
    int value;
    linked_queue_init(&queue);
    while (choice != 0) {
        printf("\n1.Enqueue 2.Dequeue 3.Display 0.Exit\nChoose: ");
        if (scanf("%d", &choice) != 1) {
            linked_queue_clear(&queue);
            return 0;
        }
        if (choice == 1) {
            printf("value: ");
            scanf("%d", &value);
            if (!linked_enqueue(&queue, value)) printf("Allocation failed\n");
        } else if (choice == 2) {
            if (linked_dequeue(&queue, &value)) printf("Dequeued %d\n", value);
            else printf("Underflow\n");
        } else if (choice == 3) linked_queue_display(&queue);
    }
    linked_queue_clear(&queue);
    return 0;
}

/*
Sample Output:
1.Enqueue 2.Dequeue 3.Display 0.Exit
Choose: 1
value: 21

1.Enqueue 2.Dequeue 3.Display 0.Exit
Choose: 1
value: 22

1.Enqueue 2.Dequeue 3.Display 0.Exit
Choose: 3
21 22

1.Enqueue 2.Dequeue 3.Display 0.Exit
Choose: 2
Dequeued 21
*/
