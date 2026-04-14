#include "stack.h"
#include <stdlib.h>

struct node;
typedef struct node Node;

struct node {
    int start;
    int end;

    Node *next;
};

//STACK create_stack() {

//}

Node* create_node(int start, int end) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (node != NULL) {
        node->start = start;
        node->end = end;
        node->next = NULL;
    }

    return node;
}

STACK stack_pop(STACK *stack) {
    Node *n = (Node *)*stack;

    if (n == NULL) return NULL;

    *stack = n->next;

    return n;
}

 
void stack_insert(STACK *stack, int start, int end) {
    Node *n = (Node *)*stack;
    Node *new = create_node(start, end);

    new->next = *stack;

    *stack = new;
}


void destroy_stack(STACK *stack) {
    Node *n = (Node *)*stack;

    if (n->next != NULL) destroy_stack((STACK)&(n->next));

    free(n);
    *stack = NULL;
}

int is_empty(STACK stack) {
    if (stack == NULL) return 1;
    return 0;
}




int get_start(STACK stack) {
        Node *n = (Node *)stack;

    return n->start;
}

int get_end(STACK stack) {
        Node *n = (Node *)stack;

    return n->end;
}