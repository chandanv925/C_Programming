/*
 * AVL Tree:
 * A self-balancing binary search tree whose left/right subtree heights differ
 * by at most one. Insertions update heights and apply left/right rotations when
 * needed, keeping lookup, insertion, and deletion near O(log n). Use it when
 * ordered data requires consistently fast operations.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    int height;
    struct Node *left;
    struct Node *right;
} Node;

static int height(const Node *node) {
    return node == NULL ? 0 : node->height;
}

static int max(int a, int b) {
    return a > b ? a : b;
}

static Node *node_create(int value) {
    Node *node = malloc(sizeof(*node));
    if (node != NULL) {
        node->value = value;
        node->height = 1;
        node->left = node->right = NULL;
    }
    return node;
}

static Node *rotate_right(Node *root) {
    Node *left = root->left;
    Node *middle = left->right;
    left->right = root;
    root->left = middle;
    root->height = max(height(root->left), height(root->right)) + 1;
    left->height = max(height(left->left), height(left->right)) + 1;
    return left;
}

static Node *rotate_left(Node *root) {
    Node *right = root->right;
    Node *middle = right->left;
    right->left = root;
    root->right = middle;
    root->height = max(height(root->left), height(root->right)) + 1;
    right->height = max(height(right->left), height(right->right)) + 1;
    return right;
}

static Node *avl_insert(Node *root, int value) {
    if (root == NULL) return node_create(value);
    if (value < root->value) root->left = avl_insert(root->left, value);
    else if (value > root->value) root->right = avl_insert(root->right, value);
    else return root;

    root->height = max(height(root->left), height(root->right)) + 1;
    int balance = height(root->left) - height(root->right);
    if (balance > 1 && value < root->left->value)
        return rotate_right(root);
    if (balance < -1 && value > root->right->value)
        return rotate_left(root);
    if (balance > 1 && value > root->left->value) {
        root->left = rotate_left(root->left);
        return rotate_right(root);
    }
    if (balance < -1 && value < root->right->value) {
        root->right = rotate_right(root->right);
        return rotate_left(root);
    }
    return root;
}

static void avl_inorder(const Node *root) {
    if (root == NULL) return;
    avl_inorder(root->left);
    printf("%d ", root->value);
    avl_inorder(root->right);
}

static void avl_destroy(Node *root) {
    if (root == NULL) return;
    avl_destroy(root->left);
    avl_destroy(root->right);
    free(root);
}

int main(void) {
    Node *root = NULL;
    int values[] = {10, 20, 30, 40, 50, 25};
    for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++)
        root = avl_insert(root, values[i]);

    avl_inorder(root);
    putchar('\n');
    avl_destroy(root);
    return EXIT_SUCCESS;
}
