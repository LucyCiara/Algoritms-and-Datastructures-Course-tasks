#include "huffman.h"
#include <stddef.h>
#include <stdlib.h>

typedef struct {
  size_t size;
  size_t capacity;
  HeapNode **array;
} Heap;

HeapNode *newNode(char data, size_t freq) {
  HeapNode *temp = calloc(1, sizeof(HeapNode));
  temp->data = data;
  temp->freq = freq;
  return temp;
}

Heap *createHeap(size_t capacity) {
  Heap *heap = malloc(sizeof(Heap));
  heap->size = 0;
  heap->capacity = capacity;
  heap->array = calloc(heap->capacity, sizeof(HeapNode *));
  return heap;
}

void swapHeapNode(HeapNode **a, HeapNode **b) {
  HeapNode *t = *a;
  *a = *b;
  *b = t;
}

void heapify(Heap *heap, size_t idx) {
  size_t smallest = idx;
  size_t left = 2 * idx + 1;
  size_t right = 2 * idx + 2;

  if (left < heap->size &&
      heap->array[left]->freq < heap->array[smallest]->freq)
    smallest = left;

  if (right < heap->size &&
      heap->array[right]->freq < heap->array[smallest]->freq)
    smallest = right;

  if (smallest != idx) {
    swapHeapNode(&heap->array[idx], &heap->array[smallest]);
    heapify(heap, smallest);
  }
}

int isSizeOne(Heap *heap) { return (heap->size == 1); }

HeapNode *extractMin(Heap *heap) {
  HeapNode *temp = heap->array[0];
  heap->array[0] = heap->array[heap->size - 1];
  --heap->size;
  heapify(heap, 0);
  return temp;
}

void insertHeap(Heap *heap, HeapNode *node) {
  ++heap->size;
  size_t i = heap->size - 1;
  while (i && node->freq < heap->array[(i - 1) / 2]->freq) {
    heap->array[i] = heap->array[(i - 1) / 2];
    i = (i - 1) / 2;
  }
  heap->array[i] = node;
}

void buildHeap(Heap *heap) {
  size_t n = heap->size - 1;
  int i;
  for (i = (n - 1) / 2; i >= 0; --i)
    heapify(heap, i);
}

int isLeaf(HeapNode *node) { return !(node->left) && !(node->right); }

Heap *createAndBuildHeap(char *data, size_t *freq, size_t size) {
  Heap *heap = createHeap(size);

  for (int i = 0; i < size; ++i)
    if (freq[i] > 0)
      heap->array[i] = newNode(data[i], freq[i]);

  heap->size = size;
  buildHeap(heap);
  return heap;
}

HeapNode *buildHuffmanTree(char data[], size_t freq[], size_t size) {
  HeapNode *left, *right, *top;
  Heap *heap = createAndBuildHeap(data, freq, size);
  while (!isSizeOne(heap)) {
    left = extractMin(heap);
    right = extractMin(heap);

    top = newNode('$', left->freq + right->freq);
    top->left = left;
    top->right = right;
    insertHeap(heap, top);
  }
  return extractMin(heap);
}
