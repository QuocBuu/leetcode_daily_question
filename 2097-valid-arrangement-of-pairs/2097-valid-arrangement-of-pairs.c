#include <stdlib.h>

#define HASH_SIZE 262147

typedef struct Node {
    int key;
    int degree;
    int head;
    struct Node* next;
} Node;

typedef struct {
    Node* to;
    int next;
} Edge;

static Node* hashTable[HASH_SIZE];

static Node* getNode(int key) {
    unsigned int h = (unsigned int)key % HASH_SIZE;
    Node* p = hashTable[h];

    while (p != NULL) {
        if (p->key == key)
            return p;

        p = p->next;
    }

    p = malloc(sizeof(Node));
    p->key = key;
    p->degree = 0;
    p->head = -1;

    p->next = hashTable[h];
    hashTable[h] = p;

    return p;
}

static void dfs(Node* u, Edge* edges, int** res, int* idx) {
    while (u->head != -1) {
        int e = u->head;
        Node* v = edges[e].to;

        // Remove edge u -> v
        u->head = edges[e].next;

        dfs(v, edges, res, idx);

        res[*idx][0] = u->key;
        res[*idx][1] = v->key;

        (*idx)--;
    }
}

int** validArrangement(int** pairs, int pairsSize, int* pairsColSize,
                       int* returnSize, int** returnColumnSizes) {
    Edge* edges = malloc(sizeof(Edge) * pairsSize);

    int** res = malloc(sizeof(int*) * pairsSize);

    *returnColumnSizes = malloc(sizeof(int) * pairsSize);
    *returnSize = pairsSize;

    for (int i = 0; i < pairsSize; i++) {
        Node* u = getNode(pairs[i][0]);
        Node* v = getNode(pairs[i][1]);

        edges[i].to = v;
        edges[i].next = u->head;
        u->head = i;

        u->degree++;
        v->degree--;

        res[i] = malloc(sizeof(int) * 2);
        (*returnColumnSizes)[i] = 2;
    }

    // Find starting node
    Node* start = getNode(pairs[0][0]);

    for (int i = 0; i < pairsSize; i++) {
        Node* u = getNode(pairs[i][0]);

        if (u->degree > 0) {
            start = u;
            break;
        }
    }

    // DFS
    int idx = pairsSize - 1;
    dfs(start, edges, res, &idx);

    // Free memory
    for (int i = 0; i < HASH_SIZE; i++) {
        Node* p = hashTable[i];

        while (p != NULL) {
            Node* tmp = p;
            p = p->next;
            free(tmp);
        }

        hashTable[i] = NULL;
    }

    free(edges);

    return res;
}