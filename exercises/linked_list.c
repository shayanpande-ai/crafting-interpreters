#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

typedef struct Node {
    char *text;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
} List;

void insert(List *list, const char *text) {
    Node *n = malloc(sizeof *n);

    if (!n) exit(EXIT_FAILURE);

    n->text = malloc(strlen(text) + 1);

    if (!n->text) {
        free(n);
        exit(EXIT_FAILURE);
    }

    strcpy(n->text, text);

    n->prev = list->tail;
    n->next = NULL;

    if (list->tail)
        list->tail->next = n;
    else
        list->head = n;

    list->tail = n;
}

Node *find(List *list, const char *text) {
    for (Node *p = list->head; p; p = p->next) {
        if (strcmp(p->text, text) == 0)
            return p;
    }

    return NULL;
}

void erase(List *list, Node *n) {
    if (!n) return;

    if (n->prev)
        n->prev->next = n->next;
    else
        list->head = n->next;

    if (n->next)
        n->next->prev = n->prev;
    else
        list->tail = n->prev;

    free(n->text);
    free(n);
}

void destroy(List *list) {
    while (list->head)
        erase(list, list->head);
}

int main(void) {
    List list = {0};

    insert(&list, "var");
    insert(&list, "print");
    insert(&list, "fun");

    assert(find(&list, "missing") == NULL);

    erase(&list, find(&list, "print"));

    assert(list.head->next == list.tail);
    assert(list.tail->prev == list.head);

    for (Node *p = list.head; p; p = p->next)
        puts(p->text);

    erase(&list, list.head);

    assert(list.head == list.tail);
    assert(list.head->prev == NULL);

    destroy(&list);

    assert(list.head == NULL);
    assert(list.tail == NULL);

    puts("All tests passed.");

    return 0;
}
