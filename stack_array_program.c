#include <stdio.h>

#define STACK_CAPACITY 100

typedef struct {
    int values[STACK_CAPACITY];
    int top;
} ArrayStack;

void array_stack_init(ArrayStack *stack) {
    stack->top = -1;
}

// stack using array: push
int array_stack_push(ArrayStack *stack, int value) {
    if (stack->top == STACK_CAPACITY - 1) return 0;
    stack->values[++stack->top] = value;
    return 1;
}

// stack using array: pop
int array_stack_pop(ArrayStack *stack, int *value) {
    if (stack->top < 0) return 0;
    *value = stack->values[stack->top--];
    return 1;
}

// stack using array: display
void array_stack_display(const ArrayStack *stack) {
    int i;
    if (stack->top < 0) {
        printf("Stack is empty\n");
        return;
    }
    for (i = stack->top; i >= 0; --i) printf("%d ", stack->values[i]);
    printf("\n");
}

int main(void) {
    ArrayStack stack;
    int choice = -1;
    int value;
    array_stack_init(&stack);
    while (choice != 0) {
        printf("\n1.Push 2.Pop 3.Display 0.Exit\nChoose: ");
        if (scanf("%d", &choice) != 1) return 0;
        if (choice == 1) {
            printf("value: ");
            scanf("%d", &value);
            if (!array_stack_push(&stack, value)) printf("Overflow\n");
        } else if (choice == 2) {
            if (array_stack_pop(&stack, &value)) printf("Popped %d\n", value);
            else printf("Underflow\n");
        } else if (choice == 3) array_stack_display(&stack);
    }
    return 0;
}

/*
Sample Output:
1.Push 2.Pop 3.Display 0.Exit
Choose: 1
value: 10

1.Push 2.Pop 3.Display 0.Exit
Choose: 1
value: 20

1.Push 2.Pop 3.Display 0.Exit
Choose: 3
20 10

1.Push 2.Pop 3.Display 0.Exit
Choose: 2
Popped 20
*/
