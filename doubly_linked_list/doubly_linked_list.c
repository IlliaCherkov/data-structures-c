#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
  int data;
  struct Node *next;
  struct Node *prev;
} Node;

typedef struct
{
  Node *head;
  Node *tail;
  int size;
} List;

// Add a new node with value at the tail (O(1) via tail).
void push_back(List *list, int value)
{
  Node *new_node = malloc(sizeof(Node));
  new_node->data = value;
  new_node->next = NULL;
  new_node->prev = NULL;

  List *current = list;
  if (current->tail == NULL)
  {
    current->tail = new_node;
    current->head = new_node;
  }
  else
  {
    current->tail->next = new_node;
    new_node->prev = current->tail;
    new_node->next = NULL;
    list->tail = new_node;
  }
  list->size++;
}
// Add a new node with value at the head.
void push_front(List *list, int value)
{
  Node *new_node = malloc(sizeof(Node));
  new_node->data = value;
  new_node->next = NULL;
  new_node->prev = NULL;

  List *current = list;
  if (current->head == NULL)
  {
    current->head = new_node;
    current->tail = new_node;
  }
  else
  {
    current->head->prev = new_node;
    new_node->next = current->head;
    new_node->prev = NULL;
    list->head = new_node;
  }
  list->size++;
}
// Print values from head to tail.
void print_forward(List list)
{
  Node *current = list.head;
  while (current != NULL)
  {
    printf("%d\n", current->data);
    current = current->next;
  }
}
// Print values from tail to head.
void print_backward(List list)
{
  Node *current = list.tail;
  while (current != NULL)
  {
    printf("%d\n", current->data);
    current = current->prev;
  }
}

// Delete Node task 3.

/*
 * delete_node - remove node n from list and free it.
 * Handles head, tail and single-node cases.
 * n must belong to list; do not use n after the call.
 */

void delete_node(List *list, Node *n)
{
  if (list->tail == n && list->head == n)
  {
    list->head = NULL;
    list->tail = NULL;
  }
  else if (list->head == n)
  {
    list->head = n->next;
    n->next->prev = NULL;
  }
  else if (list->tail == n)
  {
    list->tail = n->prev;
    n->prev->next = NULL;
  }
  else
  {
    n->prev->next = n->next;
    n->next->prev = n->prev;
  }
  list->size--;
  free(n);
}
// Insert block after N.
void insert_after(List *list, Node *n, int value)
{
  Node *new_node = malloc(sizeof(Node));

  if (new_node == NULL)
    exit(1);

  new_node->data = value;
  new_node->prev = n;

  if (n == list->tail)
  {
    n->next = new_node;
    new_node->next = NULL;
    list->tail = new_node;
  }
  else
  {
    new_node->next = n->next;
    n->next->prev = new_node;
    n->next = new_node;
  }

  list->size++;
}

// Delete the first node whose data equals value (does nothing if not found).
void delete_value(List *list, int value)
{
  Node *current = list->head;

  while (current != NULL)
  {
    if (current->data == value)
    {
      delete_node(list, current);
      return;
    }
    current = current->next;
  }
}

// Free all nodes and reset list to empty (head = tail = NULL, size = 0).
void free_list(List *list)
{
  Node *current = list->head;

  while (current != NULL)
  {
    Node *next = current->next;
    free(current);
    current = next;
  }
  list->head = NULL;

  list->tail = NULL;
  list->size = 0;
}

int main(void)
{
  // push_back & push_front manualy

  /*Node a;
  a.data = 10;
  Node b;
  b.data = 20;
  Node c;
  c.data = 30;

  a.next = &b;
  b.next = &c;
  c.next = NULL;

  a.prev = NULL;
  b.prev = &a;
  c.prev = &b;
*/
  List list; // Start with an empty list.
  list.head = NULL;
  list.tail = NULL;
  list.size = 0;

  // List: 5 10 20 30 40
  push_front(&list, 5); // 5 becomes the new head.

  push_back(&list, 10); // Add block to the tail.
  push_back(&list, 20); // Add block to the tail.
  push_back(&list, 30);
  push_back(&list, 40);

  delete_value(&list, 99);

  // insert_after(&list, list.tail, 25);

  // delete_node(&list, list.head); // Test: delete head. Expected: 10 20 30 40

  print_forward(list);

  // print_forward(_) manually

  /*Node *current = list.head;

  while (current != NULL)
  {
    printf("%d\n", current->data);
    current = current->next;
  } */

  printf("\n"); // Space between printing.

  print_backward(list);

  // print_backward manually.
  /*
  current = list.tail;

  while (current != NULL)
  {
    printf("%d\n", current->data);
    current = current->prev;
  } */

  printf("Size of list : %d\n",
         list.size); // print actual blocks counter. Expected: 4

  free_list(&list); // Clean after malloc

  printf("Size of list : %d\n",
         list.size); // print counter after free_list. Expected: 0
}
