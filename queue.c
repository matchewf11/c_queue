#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "queue.h"

struct queue {
  size_t capacity;
  size_t data_size;
  size_t length;
  size_t head; // where it comes out
  size_t tail; // where it comes in
  void *data;
};

Queue *queue_build(size_t init_cap, size_t data_size) {
  Queue *queue = malloc(sizeof(Queue));
  if (queue == NULL) {
    return NULL;
  }

  void *data = malloc(data_size * init_cap);
  if (data == NULL) {
    free(queue);
    return NULL;
  }

  queue->capacity = init_cap;
  queue->data_size = data_size;
  queue->length = 0;
  queue->head = 0;
  queue->tail = 0;
  queue->data = data;
  return queue;
}

void queue_free(Queue *queue) {
  if (queue == NULL) {
    return;
  }
  free(queue->data);
  free(queue);
}

size_t queue_length(const Queue *queue) {
  assert(queue != NULL);
  return queue->length;
}

int queue_enqueue(Queue *queue, const void *val) {
  assert(queue != NULL);
  assert(val != NULL);

  size_t ds = queue->data_size;

  if (queue->length >= queue->capacity) {
    size_t new_cap = queue->capacity == 0 ? 1 : queue->capacity * 2;
    char *new_data = malloc(ds * new_cap);
    if (new_data == NULL) {
      return -1;
    }

    char *old_data = queue->data;

    for (size_t i = 0; i < queue->length; i++) {
      size_t idx = (queue->head + i) % queue->capacity;
      memcpy(new_data + i * ds, old_data + (ds * idx), ds);
    }

    free(old_data);
    queue->capacity = new_cap;
    queue->head = 0;
    queue->tail = queue->length;
    queue->data = new_data;
  }

  memcpy((char *)queue->data + (ds * queue->tail), val, ds);
  queue->tail = (queue->tail + 1) % queue->capacity;
  queue->length++;
  return 0;
}

void queue_dequeue(Queue *queue, void *out) {
  assert(queue != NULL);
  assert(queue->length > 0);
  assert(out != NULL);

  size_t ds = queue->data_size;
  size_t head = queue->head;

  memcpy(out, (char *)queue->data + ds * head, ds);
  queue->length--;
  queue->head = (head + 1) % queue->capacity;
}

void queue_peek(const Queue *queue, void *out) {
  assert(queue != NULL);
  assert(queue->length > 0);
  assert(out != NULL);
  size_t ds = queue->data_size;
  size_t head = queue->head;
  memcpy(out, (char *)queue->data + ds * head, ds);
}
