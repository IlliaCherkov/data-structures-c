#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// One queue element: value and pointer to the next element (towards the tail).
typedef struct Node
{
  int data;
  struct Node *next;
} Node;
// Allocate a node with value and next = NULL.
// Return NULL if malloc fails (caller decides what to do).
Node *create_node(int value)
{
  Node *new_node = malloc(sizeof(Node));
  if (new_node == NULL)
    return NULL;

  new_node->data = value;
  new_node->next = NULL;

  return new_node;
}
/*
 * FIFO queue on a singly linked list.
 * head: first element (next to leave), tail: last element (just added).
 * Empty queue: head == tail == NULL. Both are NULL or both are not.
 */
typedef struct
{
  Node *head;
  Node *tail;
} Queue;
// Make the queue empty (head = tail = NULL). Call before any other function.
void queue_init(Queue *q)
{
  q->head = NULL;
  q->tail = NULL;
}
// Return true if the queue has no elements.
bool queue_is_empty(const Queue *q)
{
  return q->head == NULL;
}
// Add value at the tail in O(1) thanks to the tail pointer.
// Return false if malloc fails.
bool enqueue(Queue *q, int value)
{
  Node *new_node = create_node(value);

  if (new_node == NULL)
  {
    return false;
  }
  if (queue_is_empty(q))
  {
    q->head = new_node;
    q->tail = new_node;
    return true;
  }

  q->tail->next = new_node;
  q->tail = new_node;
  return true;
}
// Print elements from head to tail (in the order they will leave).
void queue_print(const Queue *q)
{
  Node *current = q->head;
  while (current != NULL)
  {
    printf("%d\n", current->data);
    current = current->next;
  }
}
// Free all nodes and make the queue empty (head = tail = NULL).
void queue_free(Queue *q)
{
  Node *current = q->head;
  while (current != NULL)
  {
    Node *next = current->next;
    free(current);
    current = next;
  }
  q->head = NULL;
  q->tail = NULL;
}
// Remove the head node, store its value in *out and free it.
// When the last node is removed, tail is reset to NULL too.
// Return false if the queue is empty (*out is not changed).
bool dequeue(Queue *q, int *out)
{
  if (queue_is_empty(q))
  {
    return false;
  }

  Node *old = q->head;
  *out = old->data;
  q->head = old->next;
  if (queue_is_empty(q))
    q->tail = NULL;
  free(old);
  return true;
}
// Like dequeue, but leaves the head node in place.
bool queue_peek(const Queue *q , int *out)
{
  if(queue_is_empty(q))
  {
    return false;
  }
  
  *out = q->head->data;
  return true;
  
}

int main(void)
{
  Queue q;
  queue_init(&q);

  enqueue(&q, 1);
  enqueue(&q, 2);
  enqueue(&q, 3);
  int peek;
  if(queue_peek(&q,&peek))
  {
    printf("peek : %d\n",peek);
  }
  else
  {
    printf("Queue is empty\n");
  }

  queue_print(&q);
  int out;
  for (int i = 0; i < 4; i++)
  {
    if (dequeue(&q, &out))
    {
      printf("%d\n", out);
    }
    else
    {
      printf("Queue is empty\n");
    }
  }
  enqueue(&q, 4);
  queue_print(&q);
  queue_free(&q);
}