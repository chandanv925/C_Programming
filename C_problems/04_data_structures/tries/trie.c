/*
 * Trie (Prefix Tree):
 * Stores lowercase words character by character, sharing common prefixes.
 * Supports insertion, exact word search, and prefix search. Use it for
 * autocomplete, spell checking, dictionary lookup, and prefix-based filtering.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ALPHABET_SIZE 26

typedef struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    bool terminal;
} TrieNode;

static TrieNode *trie_node_create(void) {
    return calloc(1, sizeof(TrieNode));
}

static void trie_insert(TrieNode *root, const char *word) {
    for (; *word != '\0'; word++) {
        if (*word < 'a' || *word > 'z') return;
        int index = *word - 'a';
        if (root->children[index] == NULL)
            root->children[index] = trie_node_create();
        root = root->children[index];
    }
    root->terminal = true;
}

static bool trie_search(const TrieNode *root, const char *word) {
    for (; *word != '\0'; word++) {
        if (*word < 'a' || *word > 'z') return false;
        root = root->children[*word - 'a'];
        if (root == NULL) return false;
    }
    return root->terminal;
}

static bool trie_starts_with(const TrieNode *root, const char *prefix) {
    for (; *prefix != '\0'; prefix++) {
        if (*prefix < 'a' || *prefix > 'z') return false;
        root = root->children[*prefix - 'a'];
        if (root == NULL) return false;
    }
    return true;
}

static void trie_destroy(TrieNode *root) {
    if (root == NULL) return;
    for (int i = 0; i < ALPHABET_SIZE; i++)
        trie_destroy(root->children[i]);
    free(root);
}

int main(void) {
    TrieNode *root = trie_node_create();
    if (root == NULL) return EXIT_FAILURE;

    trie_insert(root, "car");
    trie_insert(root, "cart");
    trie_insert(root, "cat");

    printf("car: %s\n", trie_search(root, "car") ? "found" : "missing");
    printf("ca prefix: %s\n", trie_starts_with(root, "ca") ? "yes" : "no");
    printf("dog: %s\n", trie_search(root, "dog") ? "found" : "missing");

    trie_destroy(root);
    return EXIT_SUCCESS;
}
