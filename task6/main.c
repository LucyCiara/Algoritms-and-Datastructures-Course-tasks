#include "huffman.h"
#include "runLength.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHUNK_READ_SIZE 4096

char *getFileLabel(char *filename, char *suffix) {
  char *period = strchr(filename, '.');
  size_t length = period ? (size_t)(period - filename) : strlen(filename);

  size_t totalLength = length + strlen(suffix) + 1;
  char *fileLabel = calloc(totalLength, sizeof(char));

  snprintf(fileLabel, totalLength, "%.*s%s", (int)length, filename, suffix);

  return fileLabel;
}

char *runLengthEncode(size_t *bytesRead, FILE *readFile, char *buffer,
                      char *filename) {
  char *fileLabel = getFileLabel(filename, ".temp");
  FILE *writeFile = fopen(fileLabel, "wb");
  while ((*bytesRead = fread(buffer, 1, CHUNK_READ_SIZE, readFile)) > 0) {
    char *output;
    size_t outputLen = encodeRL(&output, buffer, *bytesRead);
    for (size_t i = 0; i < outputLen; i++)
      fwrite(&output[i], 1, 1, writeFile);
    free(output);
  }
  fclose(writeFile);
  return fileLabel;
}

void runLengthDecode(size_t *bytesRead, FILE *readFile, char *buffer,
                     char *filename) {
  char *fileLabel = getFileLabel(filename, "Out.txt");
  FILE *writeFile = fopen(fileLabel, "wb");
  free(fileLabel);
  UnencodingState state;
  initUnencodingState(&state);
  while ((*bytesRead = fread(buffer, 1, CHUNK_READ_SIZE, readFile)) > 0) {
    char *output;
    size_t outputLen = decodeRL(&output, buffer, *bytesRead, &state);
    for (size_t i = 0; i < outputLen; i++)
      fwrite(&output[i], 1, 1, writeFile);
    free(output);
  }
  fclose(writeFile);
}

#define MAX_BYTE 256
HeapNode *huffmanInit(size_t *bytesRead, FILE *readFile, char *buffer,
                      char *filename) {
  // Create an array which functions as a map of chars and their frequencies.
  size_t counts[MAX_BYTE];
  for (int i = 0; i < MAX_BYTE; ++i)
    counts[i] = 0;
  while ((*bytesRead = fread(buffer, 1, CHUNK_READ_SIZE, readFile)) > 0)
    for (size_t i = 0; i < CHUNK_READ_SIZE; ++i)
      ++counts[(unsigned char)(buffer[i])];

  // Creates arrays of each observed byte and their frequency.
  size_t size = 0;
  char *bytes = malloc(sizeof(char));
  size_t *freq = malloc(sizeof(size_t));
  for (int i = 0; i < MAX_BYTE; ++i)
    if (counts[i] > 0) {
      ++size;
      bytes = (char *)realloc(bytes, sizeof(char[size]));
      bytes[size - 1] = (char)i;
      freq = (size_t *)realloc(freq, sizeof(size_t[size]));
      freq[size - 1] = counts[i];
    }

  // Creates a huffman tree
  return buildHuffmanTree(bytes, freq, size);
}

int main(int argc, char *argv[]) {
  char *flag;
  char *filename;
  if (argc != 3) {
    printf("\nrun program like this: 'program -flag file'\n");
    return 1;
  }
  if (argv[1][0] == '-') {
    flag = argv[1];
    filename = argv[2];
  } else {
    flag = argv[2];
    filename = argv[1];
  }

  FILE *readFile = fopen(filename, "rb");
  char buffer[CHUNK_READ_SIZE];

  size_t bytesRead;
  if (strcmp(flag, "-e") == 0 || strcmp(flag, "--encode") == 0) {
    char *fileLabel = runLengthEncode(&bytesRead, readFile, buffer, filename);
    readFile = fopen(fileLabel, "rb");
    HeapNode *huffmanTree =
        huffmanInit(&bytesRead, readFile, buffer, fileLabel);
  } else if (strcmp(flag, "-d") == 0 || strcmp(flag, "--decode") == 0) {
    runLengthDecode(&bytesRead, readFile, buffer, filename);
  } else {
    printf(
        "\nThe valid flags are: '-e' or '--encode' /// '-d' or '--decode'\n");
  }
  fclose(readFile);

  return 0;
}
