#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    int data;
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct List {
    Node *head;
    Node *tail;
    size_t size;
} List;

static void list_init(List *list) {
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

static Node* new_node(int data) {
    Node *n = malloc(sizeof *n);
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->data = data;
    n->next = NULL;
    n->prev = NULL;
    return n;
}


static bool insert_after(List *list, int data) {
    Node *n = new_node(data);
    n->next = list->head;
    list->head = n;
    if (!list->tail) list->tail = n;
    list->size++;
    return true;
}

static void print_list(const List *list) {
    Node *n = list->head;
    while (n) { printf("%d ", n->data); n = n->next; }
    printf("\n");
}

int main(void) {
    List list;
    list_init(&list);
    insert_after(&list, 10);
    insert_after(&list, 20);
    insert_after(&list, 15);
    print_list(&list);

    return 0;
}
