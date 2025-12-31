#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>

typedef struct queue Queue;

// Build a queue.
//
// @param init_cap Initial Capacity of the queue
// @param data_size Size of the data being stored
// @return Queue* if okay | NULL if failed to malloc
//
// @note Call queue_free when done using queue
Queue *queue_build(size_t init_cap, size_t data_size);

// Free a queue.
//
// @param queue Queue to free
void queue_free(Queue *queue);

// Copy an element into the queue.
//
// @param queue Queue that we will add to
// @param val Value that we will copy over
//
// @return 0 if success | -1 if failed to realloc
//
// @note make sure neither is NULL
int queue_enqueue(Queue *queue, const void *val);

// Dequeue an element form the queue.
//
// @param queue Queue that we are dequeuing from
// @param out Pointer that we are writing the value out to
//
// @note ensure lenght of queue > 0
// @note make sure both pointers are not null
void queue_dequeue(Queue *queue, void *out);

// Peek an element off the queue.
//
// @param queue Queue that we are peek an element from
// @param out Where we are writing the peeked value to
//
// @note ensure lenght of queue > 0
// @note make sure both pointers are not null
void queue_peek(const Queue *queue, void *out);

// Get length of the queue.
//
// @param queue Queue that we will get the length of
//
// @note make sure that queue is not null
size_t queue_length(const Queue *queue);

#endif
