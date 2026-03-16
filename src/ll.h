#ifndef LL_H
#define LL_H
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define u16 uint16_t

typedef struct Node {
  u16 x;
  u16 y;
  struct Node *next;
} Node;

typedef struct LinkedList {
  Node *head;
} LinkedList;

inline static LinkedList *ll_init() {
  LinkedList *ll = (LinkedList *)malloc(sizeof(LinkedList));
  if (ll == NULL) {
    printf("error allocating ll\n");
    exit(1);
  }
  ll->head = NULL;
  return ll;
}

inline static void ll_add_node(LinkedList *ll, u16 x, u16 y) {
  Node *new_node = (Node *)malloc(sizeof(Node));
  new_node->next = NULL;
  new_node->x = x;
  new_node->y = y;
  if (new_node == NULL) {
    printf("error allocating node (%u %u)\n", x, y);
    exit(1);
  }
  if (ll->head == NULL) {
    ll->head = new_node;
    return;
  }
  Node *temp = ll->head;
  while (temp->next != NULL) {
    temp = temp->next;
  }
  temp->next = new_node;
  return;
}

inline static void ll_print_all(LinkedList *ll) {
  for (Node *curr = ll->head; curr != NULL; curr = curr->next) {
    printf("x=%u y=%u\n", curr->x, curr->y);
  }
}

inline static void ll_free(LinkedList *ll) {
  if (ll == NULL) {
    return;
  }
  Node *curr = ll->head;
  while (curr != NULL) {
    Node *next = curr->next;
    free(curr);
    curr = next;
  }
  free(ll);
  return;
}

// keeps ll alive
inline static void ll_clear(LinkedList *ll) {
  Node *curr = ll->head;
  while (curr != NULL) {
    Node *next = curr->next;
    free(curr);
    curr = next;
  }
  ll->head = NULL;
}

#endif // LL_H
