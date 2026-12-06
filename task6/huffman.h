#ifndef HUFFMAN_H_
#define HUFFMAN_H_
#include <stddef.h>

typedef struct heapNode {
  char data;
  size_t freq;
  struct heapNode *left, *right;
} HeapNode;

typedef struct {
  size_t size;
  size_t capacity;
  HeapNode **array;
} Heap;

HeapNode *newNode(char data, size_t freq);

Heap *creatHeap(size_t capacity);

void swapNodes(HeapNode **a, HeapNode **b);

void heapify(Heap *heap, size_t idx);

int isSizeOne(Heap *heap);

HeapNode *extractMin(Heap *heap);

void insertHeap(Heap *heap, HeapNode *node);

void buildHeap(Heap *heap);

int isLeaf(HeapNode *node);

Heap *createAndBuildHeap(char data[], size_t freq[], size_t size);

HeapNode *buildHuffmanTree(char data[], size_t freq[], size_t size);

#endif
