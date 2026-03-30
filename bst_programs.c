#include <stdio.h>
#include <stdlib.h>

typedef struct BstNode {
    int value;
    struct BstNode *left;
    struct BstNode *right;
} BstNode;

BstNode *new_node(int value) {
    BstNode *node = (BstNode *)malloc(sizeof(BstNode));
    if (node == NULL) return NULL;
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// binary search tree insertion
BstNode *insert_bst(BstNode *root, int value) {
    if (root == NULL) return new_node(value);
    if (value < root->value) root->left = insert_bst(root->left, value);
    else if (value > root->value) root->right = insert_bst(root->right, value);
    return root;
}

// search in binary search tree
BstNode *search_bst(BstNode *root, int value) {
    if (root == NULL || root->value == value) return root;
    if (value < root->value) return search_bst(root->left, value);
    return search_bst(root->right, value);
}

BstNode *min_node(BstNode *node) {
    while (node != NULL && node->left != NULL) {
        node = node->left;
    }
    return node;
}

// delete node from binary search tree
BstNode *delete_bst(BstNode *root, int value) {
    if (root == NULL) return NULL;
    if (value < root->value) root->left = delete_bst(root->left, value);
    else if (value > root->value) root->right = delete_bst(root->right, value);
    else {
        if (root->left == NULL) {
            BstNode *right = root->right;
            free(root);
            return right;
        }
        if (root->right == NULL) {
            BstNode *left = root->left;
            free(root);
            return left;
        }
        BstNode *successor = min_node(root->right);
        root->value = successor->value;
        root->right = delete_bst(root->right, successor->value);
    }
    return root;
}

void inorder(const BstNode *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->value);
    inorder(root->right);
}

void free_bst(BstNode *root) {
    if (root == NULL) return;
    free_bst(root->left);
    free_bst(root->right);
    free(root);
}

int main(void) {
    BstNode *root = NULL;
    int choice = -1;
    while (choice != 0) {
        int value;
        printf("\n1.Insert 2.Search 3.Delete 4.DisplayInorder 0.Exit\nChoose: ");
        if (scanf("%d", &choice) != 1) {
            free_bst(root);
            return 0;
        }
        if (choice == 1) {
            printf("value: ");
            scanf("%d", &value);
            root = insert_bst(root, value);
        } else if (choice == 2) {
            printf("value: ");
            scanf("%d", &value);
            if (search_bst(root, value) != NULL) {
                printf("Found\n");
            } else {
                printf("Not found\n");
            }
        } else if (choice == 3) {
            printf("value: ");
            scanf("%d", &value);
            root = delete_bst(root, value);
        } else if (choice == 4) {
            inorder(root);
            printf("\n");
        }
    }
    free_bst(root);
    return 0;
}

/*
Sample Output:
1.Insert 2.Search 3.Delete 4.DisplayInorder 0.Exit
Choose: 1
value: 50

1.Insert 2.Search 3.Delete 4.DisplayInorder 0.Exit
Choose: 1
value: 30

1.Insert 2.Search 3.Delete 4.DisplayInorder 0.Exit
Choose: 1
value: 70

1.Insert 2.Search 3.Delete 4.DisplayInorder 0.Exit
Choose: 4
30 50 70

1.Insert 2.Search 3.Delete 4.DisplayInorder 0.Exit
Choose: 2
value: 30
Found

1.Insert 2.Search 3.Delete 4.DisplayInorder 0.Exit
Choose: 3
value: 50

1.Insert 2.Search 3.Delete 4.DisplayInorder 0.Exit
Choose: 4
30 70
*/
