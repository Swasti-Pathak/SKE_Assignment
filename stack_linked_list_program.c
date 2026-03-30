#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

// stack using linked list: push
int linked_stack_push(Node **head, int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL) return 0;
    node->value = value;
    node->next = *head;
    *head = node;
    return 1;
}

// stack using linked list: pop
int linked_stack_pop(Node **head, int *value) {
    Node *temp;
    if (*head == NULL) return 0;
    temp = *head;
    *value = temp->value;
    *head = temp->next;
    free(temp);
    return 1;
}

// stack using linked list: display
void linked_stack_display(const Node *head) {
    if (head == NULL) {
        printf("Stack is empty\n");
        return;
    }
    while (head != NULL) {
        printf("%d ", head->value);
        head = head->next;
    }
    printf("\n");
}

void linked_stack_clear(Node **head) {
    int value;
    while (linked_stack_pop(head, &value)) {}
}

int main(void) {
    Node *head = NULL;
    int choice = -1;
    int value;
    while (choice != 0) {
        printf("\n1.Push 2.Pop 3.Display 0.Exit\nChoose: ");
        if (scanf("%d", &choice) != 1) {
            linked_stack_clear(&head);
            return 0;
        }
        if (choice == 1) {
            printf("value: ");
            scanf("%d", &value);
            if (!linked_stack_push(&head, value)) printf("Allocation failed\n");
        } else if (choice == 2) {
            if (linked_stack_pop(&head, &value)) printf("Popped %d\n", value);
            else printf("Underflow\n");
        } else if (choice == 3) linked_stack_display(head);
    }
    linked_stack_clear(&head);
    return 0;
}

/*
Sample Output:
1.Push 2.Pop 3.Display 0.Exit
Choose: 1
value: 30

1.Push 2.Pop 3.Display 0.Exit
Choose: 1
value: 40

1.Push 2.Pop 3.Display 0.Exit
Choose: 3
40 30

1.Push 2.Pop 3.Display 0.Exit
Choose: 2
Popped 40
*/
