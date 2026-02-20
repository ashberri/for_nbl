#ifndef myfile_H_
#define myfile_H_

/**
* Name: Ashley Zhuge
* Date: Thu 89 Feb
* File: myfile.h for A05
*
* Note for self: .h files are header files 
(   that work like interfaces in Java.
**/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Node struct, each holding a line */
typedef struct lineNode {
    char lineText[256];
    struct lineNode* next;
    struct lineNode* prev;
} lineNode;

/* linked list of line nodes */
typedef struct {
    int num_lines;
    lineNode* head;
    lineNode* tail;
} myfile;

extern int load(myfile* file, const char* filename);
extern int save(myfile* file, const char* filename);
extern void close(myfile* file);

#endif
