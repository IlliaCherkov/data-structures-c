#include <stdbool.h>
#include <stdio.h>

// Max number of elements the buffer can hold (size of the data array).
#define RB_CAPACITY 5

/*
 * FIFO ring buffer on a fixed array, no malloc.
 * head: index of the next element to get.
 * tail: index of the next free cell to put into.
 * count: number of elements stored now.
 * Indices wrap from the last cell to 0: next = (i + 1) % RB_CAPACITY.
 * head == tail both when empty and when full, so count decides which.
 */
typedef struct RingBuffer
{
  int data[RB_CAPACITY];
  int head;
  int tail;
  int count;
} RingBuffer;

// Make the buffer empty (head = tail = count = 0). Call before any other
// function.
void rb_init(RingBuffer *q)
{
  q->count = 0;
  q->tail = 0;
  q->head = 0;
}

// Return true if the buffer has no elements (count == 0).
bool rb_is_empty(const RingBuffer *q)
{
  return q->count == 0;
}

// Return true if no more elements fit (count == RB_CAPACITY).
bool rb_is_full(const RingBuffer *q)
{
  return q->count == RB_CAPACITY;
}

// Put value into the tail cell and move tail forward with wrap-around.
// Return false if the buffer is full (value is not stored).
bool rb_put(RingBuffer *q, int value)
{
  if (rb_is_full(q))
  {
    return false;
  }

  q->data[q->tail] = value;
  q->tail = (q->tail + 1) % RB_CAPACITY;
  q->count++;
  return true;
}
// Print count elements starting from head, wrapping past the end of the array
// (FIFO order, not cell order).
void rb_print(const RingBuffer *q)
{
  for (int i = 0; i < q->count; i++)
  {
    printf("%d\n", q->data[(q->head + i) % RB_CAPACITY]);
  }
}

// Take the value from the head cell into *out and move head forward with
// wrap-around. The old value stays in the cell but is treated as free. Return
// false if the buffer is empty (*out is not changed).
bool rb_get(RingBuffer *q, int *out)
{
  if (rb_is_empty(q))
  {
    return false;
  }

  *out = q->data[q->head];
  q->head = (q->head + 1) % RB_CAPACITY;
  q->count--;
  return true;
}
// Like rb_get, but leaves head and count unchanged.
bool rb_peek(const RingBuffer *q, int *out)
{
  if (rb_is_empty(q))
  {
    return false;
  }

  *out = q->data[q->head];
  return true;
}

int main(void)
{
  RingBuffer f;
  rb_init(&f);

  rb_put(&f, 1);
  rb_put(&f, 2);
  rb_put(&f, 3);
  rb_put(&f, 4);
  rb_put(&f, 5);
  rb_put(&f, 6);

  int out;
  for (int i = 0; i < 2; i++)
  {
    if (rb_get(&f, &out))
    {
      printf("get : %d\n", out);
    }
  }
  rb_put(&f, 6);
  rb_put(&f, 7);
  rb_print(&f);

  int peek;
  if (rb_peek(&f, &peek))
  {
    printf("peek number : %d\n", peek);
  }

  int get;
  for (int k = 0; k < 7; k++)
  {
    if (rb_get(&f, &get))
    {
      printf("get: %d\n", get);
    }
    else
    {
      printf("Buffer is empty\n");
    }
  }
}