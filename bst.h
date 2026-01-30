#ifndef BST_H
#define BST_H

#include "patient.h"
#include "queue.h"

typedef struct BSTNode {
    Patient data;
    struct BSTNode* left;
    struct BSTNode* right;
} BSTNode;

// Core BST functions
BSTNode* createBSTNode(Patient p);
BSTNode* insertBST(BSTNode* root, Patient p);
BSTNode* deleteBST(BSTNode* root, int id);
BSTNode* findMax(BSTNode* root);
BSTNode* searchBST(BSTNode* root, int id);
void inorderBST(BSTNode* root);

// CSV
void saveToCSV(BSTNode* root, Queue* normalQueue, const char* filename);
BSTNode* loadFromCSV(Queue* normalQueue, const char* filename);

// Doctor & treatment
void assignDoctor(BSTNode* root, Queue* normalQueue);
BSTNode* treatPatient(BSTNode** root, Queue* normalQueue);

#endif
