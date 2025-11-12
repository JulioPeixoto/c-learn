#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
    struct Node *prev;
} Node;

static Node* new_node(int data) {
    Node *n = malloc(sizeof *n);
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->data = data;
    n->next = NULL;
    n->prev = NULL;
    return n;
}


void insert_after(Node *a, Node *b) {
    b->next = a->next;
    b->prev = a;      
}

void print_forward(const Node *n) {
    while (n) { printf("%d ", n->data); n = n->next; }
    printf("\n");
}

int main(void) {
    Node *n1 = new_node(10);
    Node *n2 = new_node(20);
    Node *n3 = new_node(15);

    insert_after(n1, n2); // 10 -> 20   ; n2->prev = n1
    insert_after(n1, n3); // 10 -> 15 -> 20 ; n3->prev = n1; n2->prev continua NULL

    print_forward(n1); // 10 15 20

    // Observações:
    // - n3->prev == n1 (ok)
    // - n2->prev segue NULL (não foi ajustado) — “prev parcial”

    // liberar
    while (n1) { Node *nx = n1->next; free(n1); n1 = nx; }
    return 0;
}
