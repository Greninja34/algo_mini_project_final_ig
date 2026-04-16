#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 10

// Node for hash table chaining
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Basic Hash Set
typedef struct {
    Node* table[TABLE_SIZE];
} HashSet;

void initHashSet(HashSet* set) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        set->table[i] = NULL;
    }
}

// Simple modulo hash function
int hashFunction(int key) {
    return abs(key) % TABLE_SIZE;
}

// Check if element exists in the set (O(1) expected time)
int exists(HashSet* set, int key) {
    int hashIndex = hashFunction(key);
    Node* curr = set->table[hashIndex];
    while (curr != NULL) {
        if (curr->data == key) {
            return 1; // Found
        }
        curr = curr->next;
    }
    return 0; // Not found
}

// Insert an element into the set (O(1) expected time)
void insert(HashSet* set, int key) {
    int hashIndex = hashFunction(key);
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = key;
    newNode->next = set->table[hashIndex];
    set->table[hashIndex] = newNode;
}

// Function to detect duplicates in O(n) average time using Hash Set
void detectDuplicates(int array[], int size) {
    HashSet set;
    initHashSet(&set);
    
    int duplicatesFound = 0;
    
    printf("Duplicates detected:\n");
    for (int i = 0; i < size; i++) {
        if (exists(&set, array[i])) {
            printf("- Duplicate found: %d\n", array[i]);
            duplicatesFound++;
        } else {
            insert(&set, array[i]);
        }
    }
    
    if (duplicatesFound == 0) {
        printf("- No duplicates found.\n");
    }
    printf("\nTotal duplicates: %d\n", duplicatesFound);
}

int main() {
    printf("--- Q1(c) Duplicate Detection via Hash Set ---\n");
    
    int databaseEntries[] = {105, 203, 105, 442, 609, 203, 718, 442, 909};
    int n = sizeof(databaseEntries) / sizeof(databaseEntries[0]);
    
    printf("Database stream: ");
    for(int i = 0; i < n; i++) printf("%d ", databaseEntries[i]);
    printf("\n\n");
    
    detectDuplicates(databaseEntries, n);
    
    return 0;
}
