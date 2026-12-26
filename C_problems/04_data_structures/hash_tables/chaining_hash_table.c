/*
 * Hash Table with Separate Chaining:
 * Maps string keys to integer values using a hash function and linked lists
 * for collisions. Supports put/update, get, remove, and destroy. Use it for
 * fast dictionary-like lookup when average O(1) access is desired.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Entry {
    char *key;
    int value;
    struct Entry *next;
} Entry;

typedef struct {
    Entry **buckets;
    size_t capacity;
} HashTable;

static unsigned long hash_string(const char *text, size_t capacity) {
    unsigned long hash = 5381;
    int character;
    while ((character = (unsigned char)*text++) != 0)
        hash = ((hash << 5) + hash) + (unsigned long)character;
    return hash % capacity;
}

static HashTable hash_table_create(size_t capacity) {
    HashTable table = {calloc(capacity, sizeof(*table.buckets)), capacity};
    if (capacity == 0 || table.buckets == NULL) {
        table.buckets = NULL;
        table.capacity = 0;
    }
    return table;
}

static int hash_table_put(HashTable *table, const char *key, int value) {
    size_t bucket = hash_string(key, table->capacity);
    for (Entry *entry = table->buckets[bucket]; entry != NULL; entry = entry->next) {
        if (strcmp(entry->key, key) == 0) {
            entry->value = value;
            return 1;
        }
    }

    Entry *entry = malloc(sizeof(*entry));
    if (entry == NULL) return 0;
    entry->key = malloc(strlen(key) + 1);
    if (entry->key == NULL) {
        free(entry);
        return 0;
    }
    strcpy(entry->key, key);
    entry->value = value;
    entry->next = table->buckets[bucket];
    table->buckets[bucket] = entry;
    return 1;
}

static int hash_table_get(const HashTable *table, const char *key, int *value) {
    size_t bucket = hash_string(key, table->capacity);
    for (Entry *entry = table->buckets[bucket]; entry != NULL; entry = entry->next) {
        if (strcmp(entry->key, key) == 0) {
            *value = entry->value;
            return 1;
        }
    }
    return 0;
}

static int hash_table_remove(HashTable *table, const char *key) {
    size_t bucket = hash_string(key, table->capacity);
    Entry **link = &table->buckets[bucket];
    while (*link != NULL) {
        Entry *entry = *link;
        if (strcmp(entry->key, key) == 0) {
            *link = entry->next;
            free(entry->key);
            free(entry);
            return 1;
        }
        link = &entry->next;
    }
    return 0;
}

static void hash_table_destroy(HashTable *table) {
    for (size_t i = 0; i < table->capacity; i++) {
        Entry *entry = table->buckets[i];
        while (entry != NULL) {
            Entry *next = entry->next;
            free(entry->key);
            free(entry);
            entry = next;
        }
    }
    free(table->buckets);
    table->buckets = NULL;
    table->capacity = 0;
}

int main(void) {
    HashTable table = hash_table_create(10);
    if (table.buckets == NULL) return EXIT_FAILURE;

    hash_table_put(&table, "apple", 10);
    hash_table_put(&table, "banana", 20);
    hash_table_put(&table, "apple", 15);

    int value;
    if (hash_table_get(&table, "apple", &value))
        printf("apple=%d\n", value);
    hash_table_remove(&table, "banana");

    hash_table_destroy(&table);
    return EXIT_SUCCESS;
}
