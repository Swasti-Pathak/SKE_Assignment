#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode {
    int value;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

// create binary tree
TreeNode *create_binary_tree(void) {
    int value;
    TreeNode *node;
    if (scanf("%d", &value) != 1) return NULL;
    if (value == -1) return NULL;
    node = (TreeNode *)malloc(sizeof(TreeNode));
    if (node == NULL) return NULL;
    node->value = value;
    node->left = create_binary_tree();
    node->right = create_binary_tree();
    return node;
}

// tree traversal: inorder
void inorder(const TreeNode *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->value);
    inorder(root->right);
}

// tree traversal: preorder
void preorder(const TreeNode *root) {
    if (root == NULL) return;
    printf("%d ", root->value);
    preorder(root->left);
    preorder(root->right);
}

// tree traversal: postorder
void postorder(const TreeNode *root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->value);
}

// count nodes in binary tree
int count_nodes(const TreeNode *root) {
    if (root == NULL) return 0;
    return 1 + count_nodes(root->left) + count_nodes(root->right);
}

void free_tree(TreeNode *root) {
    if (root == NULL) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main(void) {
    TreeNode *root = NULL;
    int choice = -1;
    while (choice != 0) {
        printf("\n1.CreateBinaryTree 2.Inorder 3.Preorder 4.Postorder 5.CountNodes 0.Exit\nChoose: ");
        if (scanf("%d", &choice) != 1) {
            free_tree(root);
            return 0;
        }
        if (choice == 1) {
            free_tree(root);
            root = NULL;
            printf("Enter tree in preorder with -1 for NULL:\n");
            root = create_binary_tree();
        } else if (choice == 2) {
            inorder(root);
            printf("\n");
        } else if (choice == 3) {
            preorder(root);
            printf("\n");
        } else if (choice == 4) {
            postorder(root);
            printf("\n");
        } else if (choice == 5) {
            printf("Node count = %d\n", count_nodes(root));
        }
    }
    free_tree(root);
    return 0;
}

/*
Sample Output:
1.CreateBinaryTree 2.Inorder 3.Preorder 4.Postorder 5.CountNodes 0.Exit
Choose: 1
Enter tree in preorder with -1 for NULL:
1 2 -1 -1 3 -1 -1

1.CreateBinaryTree 2.Inorder 3.Preorder 4.Postorder 5.CountNodes 0.Exit
Choose: 2
2 1 3

1.CreateBinaryTree 2.Inorder 3.Preorder 4.Postorder 5.CountNodes 0.Exit
Choose: 3
1 2 3

1.CreateBinaryTree 2.Inorder 3.Preorder 4.Postorder 5.CountNodes 0.Exit
Choose: 4
2 3 1

1.CreateBinaryTree 2.Inorder 3.Preorder 4.Postorder 5.CountNodes 0.Exit
Choose: 5
Node count = 3
*/
