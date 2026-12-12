// ds.h
// Hand-made data structures: MinHeap, Stack and circular Queue.
// Owner: Member 2.

#ifndef DS_H
#define DS_H

#include "common.h"

struct HeapNode { int city; int key; };
struct MinHeap  { HeapNode data[100]; int size; };
struct Stack    { int data[MAX_CITIES]; int top; };
struct Queue    { int data[MAX_CITIES]; int front; int rear; int count; };

void initHeap(MinHeap& heap);
void heapInsert(MinHeap& heap, int city, int key);
HeapNode heapExtractMin(MinHeap& heap);
bool heapEmpty(const MinHeap& heap);

void initStack(Stack& stack);
void push(Stack& stack, int value);
int  pop(Stack& stack);
bool stackEmpty(const Stack& stack);

void initQueue(Queue& queue);
void enqueue(Queue& queue, int value);
int  dequeue(Queue& queue);
bool queueEmpty(const Queue& queue);

#endif
