// ds.cpp
// Implements MinHeap, Stack and circular Queue.
// Owner: Member 2.

#include "ds.h"

// Initialises the binary min-heap.
void initHeap(MinHeap& heap)
{
    heap.size = 0;
}

// Inserts a node and restores the min-heap order.
void heapInsert(MinHeap& heap, int city, int key)
{
    // Ignore insertion when the fixed-size heap is full.
    if (heap.size >= 100)
    {
        return;
    }

    int currentIndex = heap.size;

    heap.data[currentIndex].city = city;
    heap.data[currentIndex].key = key;
    heap.size++;

    while (currentIndex > 0)
    {
        int parentIndex = (currentIndex - 1) / 2;

        if (heap.data[parentIndex].key <= heap.data[currentIndex].key)
        {
            break;
        }

        HeapNode temporary = heap.data[parentIndex];
        heap.data[parentIndex] = heap.data[currentIndex];
        heap.data[currentIndex] = temporary;

        currentIndex = parentIndex;
    }
}

// Removes and returns the node with the smallest key.
HeapNode heapExtractMin(MinHeap& heap)
{
    HeapNode minimumNode;
    minimumNode.city = -1;
    minimumNode.key = INFINITY_VALUE;

    if (heap.size == 0)
    {
        return minimumNode;
    }

    minimumNode = heap.data[0];
    heap.size--;

    if (heap.size > 0)
    {
        heap.data[0] = heap.data[heap.size];

        int currentIndex = 0;

        while (true)
        {
            int leftChild = (2 * currentIndex) + 1;
            int rightChild = (2 * currentIndex) + 2;
            int smallestIndex = currentIndex;

            if (leftChild < heap.size &&
                heap.data[leftChild].key < heap.data[smallestIndex].key)
            {
                smallestIndex = leftChild;
            }

            if (rightChild < heap.size &&
                heap.data[rightChild].key < heap.data[smallestIndex].key)
            {
                smallestIndex = rightChild;
            }

            if (smallestIndex == currentIndex)
            {
                break;
            }

            HeapNode temporary = heap.data[currentIndex];
            heap.data[currentIndex] = heap.data[smallestIndex];
            heap.data[smallestIndex] = temporary;

            currentIndex = smallestIndex;
        }
    }

    return minimumNode;
}

// Checks whether the heap is empty.
bool heapEmpty(const MinHeap& heap)
{
    return heap.size == 0;
}

// Initialises the stack.
void initStack(Stack& stack)
{
    stack.top = -1;
}

// Pushes a value onto the stack.
void push(Stack& stack, int value)
{
    if (stack.top >= MAX_CITIES - 1)
    {
        return;
    }

    stack.top++;
    stack.data[stack.top] = value;
}

// Removes and returns the top stack value.
int pop(Stack& stack)
{
    if (stack.top == -1)
    {
        return -1;
    }

    int value = stack.data[stack.top];
    stack.top--;

    return value;
}

// Checks whether the stack is empty.
bool stackEmpty(const Stack& stack)
{
    return stack.top == -1;
}

// Initialises the circular queue.
void initQueue(Queue& queue)
{
    queue.front = 0;
    queue.rear = -1;
    queue.count = 0;
}

// Adds a value to the circular queue.
void enqueue(Queue& queue, int value)
{
    if (queue.count == MAX_CITIES)
    {
        return;
    }

    queue.rear = (queue.rear + 1) % MAX_CITIES;
    queue.data[queue.rear] = value;
    queue.count++;
}

// Removes and returns the front queue value.
int dequeue(Queue& queue)
{
    if (queue.count == 0)
    {
        return -1;
    }

    int value = queue.data[queue.front];
    queue.front = (queue.front + 1) % MAX_CITIES;
    queue.count--;

    return value;
}

// Checks whether the queue is empty.
bool queueEmpty(const Queue& queue)
{
    return queue.count == 0;
}
