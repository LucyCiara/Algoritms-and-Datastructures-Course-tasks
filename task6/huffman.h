#ifndef HUFFMAN_H_
#define HUFFMAN_H_
#include <stddef.h>

typedef struct heapNode {
  char data;
  size_t freq;
  struct heapNode *left, *right;
} HeapNode;

int isLeaf(HeapNode *node);

HeapNode *buildHuffmanTree(char data[], size_t freq[], size_t size);

#endif
