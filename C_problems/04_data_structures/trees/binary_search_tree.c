/*
 * Binary Search Tree (BST):
 * Each node has a smaller left subtree and a larger right subtree. This example
 * implements insert, search, delete, inorder traversal, and destruction.
 * Inorder traversal prints values in ascending order. Use a BST for ordered
 * lookup, insertion, deletion, and range-based operations.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *left;
    struct Node *right;
} Node;

static Node *node_create(int value) {
    Node *node = malloc(sizeof(*node));
    if (node != NULL) {
        node->value = value;
        node->left = node->right = NULL;
    }
    return node;
}

static Node *bst_insert(Node *root, int value) {
    if (root == NULL) return node_create(value);
    if (value < root->value) root->left = bst_insert(root->left, value);
    else if (value > root->value) root->right = bst_insert(root->right, value);
    return root;
}

static Node *bst_search(Node *root, int value) {
    while (root != NULL && root->value != value)
        root = value < root->value ? root->left : root->right;
    return root;
}

static Node *minimum(Node *root) {
    while (root != NULL && root->left != NULL) root = root->left;
    return root;
}

static Node *bst_delete(Node *root, int value) {
    if (root == NULL) return NULL;
    if (value < root->value) root->left = bst_delete(root->left, value);
    else if (value > root->value) root->right = bst_delete(root->right, value);
    else {
        if (root->left == NULL) {
            Node *right = root->right;
            free(root);
            return right;
        }
        if (root->right == NULL) {
            Node *left = root->left;
            free(root);
            return left;
        }
        Node *successor = minimum(root->right);
        root->value = successor->value;
        root->right = bst_delete(root->right, successor->value);
    }
    return root;
}

static void bst_inorder(const Node *root) {
    if (root == NULL) return;
    bst_inorder(root->left);
    printf("%d ", root->value);
    bst_inorder(root->right);
}

static void bst_destroy(Node *root) {
    if (root == NULL) return;
    bst_destroy(root->left);
    bst_destroy(root->right);
    free(root);
}

int main(void) {
    Node *root = NULL;
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++)
        root = bst_insert(root, values[i]);

    bst_inorder(root);
    putchar('\n');
    root = bst_delete(root, 50);
    bst_inorder(root);
    putchar('\n');
    printf("Search 60: %s\n", bst_search(root, 60) ? "found" : "missing");

    bst_destroy(root);
    return EXIT_SUCCESS;
}
