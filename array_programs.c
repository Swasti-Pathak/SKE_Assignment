#include <stdio.h>

#define MAX_SIZE 1000

void display_array(const int array[], int size) {
    int index;
    if (size <= 0) {
        printf("Array is empty\n");
        return;
    }
    for (index = 0; index < size; ++index)
        printf("%d ", array[index]);
    printf("\n");
}

// largest element in array
int largest_element(const int array[], int size) {
    int index;
    int largest = array[0];
    for (index = 1; index < size; ++index)
        if (array[index] > largest) largest = array[index];
    return largest;
}

// insert element in array
int insert_element(int array[], int *size, int position, int value) {
    int index;
    if (*size >= MAX_SIZE || position < 0 || position > *size) return 0;
    for (index = *size; index > position; --index)
        array[index] = array[index - 1];
    array[position] = value;
    ++(*size);
    return 1;
}

// delete element from array
int delete_element(int array[], int *size, int position) {
    int index;
    if (*size <= 0 || position < 0 || position >= *size) return 0;
    for (index = position; index < *size - 1; ++index)
        array[index] = array[index + 1];
    --(*size);
    return 1;
}

// bubble sort
void bubble_sort(int array[], int size) {
    int i;
    for (i = 0; i < size - 1; ++i) {
        int j;
        int swapped = 0;
        for (j = 0; j < size - i - 1; ++j) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

// linear search
int linear_search(const int array[], int size, int target) {
    int index;
    for (index = 0; index < size; ++index)
        if (array[index] == target) return index;
    return -1;
}

int main(void) {
    int array[MAX_SIZE];
    int size;
    int choice = -1;
    int i;
    printf("Initial size: ");
    if (scanf("%d", &size) != 1 || size < 0 || size > MAX_SIZE) return 0;
    for (i = 0; i < size; ++i) scanf("%d", &array[i]);
    while (choice != 0) {
        printf("\n1.Largest 2.Insert 3.Delete 4.BubbleSort 5.LinearSearch 6.Display 0.Exit\nChoose: ");
        if (scanf("%d", &choice) != 1) return 0;
        if (choice == 1) {
            if (size > 0) printf("Largest = %d\n", largest_element(array, size));
            else printf("Array is empty\n");
        } else if (choice == 2) {
            int position;
            int value;
            printf("position value: ");
            scanf("%d%d", &position, &value);
            if (insert_element(array, &size, position, value)) {
                display_array(array, size);
            } else {
                printf("Insertion failed\n");
            }
        } else if (choice == 3) {
            int position;
            printf("position: ");
            scanf("%d", &position);
            if (delete_element(array, &size, position)) {
                display_array(array, size);
            } else {
                printf("Deletion failed\n");
            }
        } else if (choice == 4) {
            bubble_sort(array, size);
            display_array(array, size);
        } else if (choice == 5) {
            int target;
            int index;
            printf("target: ");
            scanf("%d", &target);
            index = linear_search(array, size, target);
            if (index >= 0) printf("Found at index %d\n", index);
            else printf("Not found\n");
        } else if (choice == 6) display_array(array, size);
    }
    return 0;
}

/*
Sample Output:
Initial size: 5
10 25 7 14 3

1.Largest 2.Insert 3.Delete 4.BubbleSort 5.LinearSearch 6.Display 0.Exit
Choose: 1
Largest = 25

1.Largest 2.Insert 3.Delete 4.BubbleSort 5.LinearSearch 6.Display 0.Exit
Choose: 2
position value: 2 99
10 25 99 7 14 3

1.Largest 2.Insert 3.Delete 4.BubbleSort 5.LinearSearch 6.Display 0.Exit
Choose: 3
position: 4
10 25 99 7 3

1.Largest 2.Insert 3.Delete 4.BubbleSort 5.LinearSearch 6.Display 0.Exit
Choose: 4
3 7 10 25 99

1.Largest 2.Insert 3.Delete 4.BubbleSort 5.LinearSearch 6.Display 0.Exit
Choose: 5
target: 25
Found at index 3
*/
