#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"
#include "queue.h"

// Create node
BSTNode* createBSTNode(Patient p) {
    BSTNode* node = (BSTNode*)malloc(sizeof(BSTNode));
    node->data = p;
    node->left = node->right = NULL;
    return node;
}

// Insert by priority
BSTNode* insertBST(BSTNode* root, Patient p) {
    if (!root) return createBSTNode(p);

    if (p.priority < root->data.priority)
        root->left = insertBST(root->left, p);
    else
        root->right = insertBST(root->right, p);

    return root;
}

BSTNode* findMax(BSTNode* root) {
    while (root && root->right)
        root = root->right;
    return root;
}

BSTNode* deleteBST(BSTNode* root, int id) {
    if (!root) return NULL;

    if (root->data.id == id) {
        if (!root->left && !root->right) {
            free(root);
            return NULL;
        }
        if (!root->left) {
            BSTNode* temp = root->right;
            free(root);
            return temp;
        }
        if (!root->right) {
            BSTNode* temp = root->left;
            free(root);
            return temp;
        }

        BSTNode* temp = findMax(root->left);
        root->data = temp->data;
        root->left = deleteBST(root->left, temp->data.id);
        return root;
    }

    root->left = deleteBST(root->left, id);
    root->right = deleteBST(root->right, id);
    return root;
}

BSTNode* searchBST(BSTNode* root, int id) {
    if (!root) return NULL;
    if (root->data.id == id) return root;

    BSTNode* left = searchBST(root->left, id);
    if (left) return left;

    return searchBST(root->right, id);
}

void inorderBST(BSTNode* root) {
    if (!root) return;

    inorderBST(root->right);
    printf("ID:%d | Name:%s | Age:%d | Disease:%s | Priority:%d | Doctor:%s\n",
           root->data.id, root->data.name, root->data.age,
           root->data.disease, root->data.priority, root->data.doctor);
    inorderBST(root->left);
}

// CSV helpers
void saveBSTHelper(BSTNode* root, FILE* fp) {
    if (!root) return;

    saveBSTHelper(root->left, fp);
    fprintf(fp, "%d,%s,%d,%s,%d,%s\n",
            root->data.id, root->data.name, root->data.age,
            root->data.disease, root->data.priority, root->data.doctor);
    saveBSTHelper(root->right, fp);
}

void saveToCSV(BSTNode* root, Queue* normalQueue, const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) return;

    saveBSTHelper(root, fp);

    QueueNode* temp = normalQueue->front;
    while (temp) {
        Patient p = temp->data;
        fprintf(fp, "%d,%s,%d,%s,%d,%s\n",
                p.id, p.name, p.age, p.disease, p.priority, p.doctor);
        temp = temp->next;
    }

    fclose(fp);
}

BSTNode* loadFromCSV(Queue* normalQueue, const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (!fp) return NULL;

    BSTNode* root = NULL;
    char line[200];

    while (fgets(line, sizeof(line), fp)) {
        Patient p;
        sscanf(line, "%d,%49[^,],%d,%49[^,],%d,%49[^\n]",
               &p.id, p.name, &p.age, p.disease, &p.priority, p.doctor);

        if (p.priority == 1)
            root = insertBST(root, p);
        else
            enqueue(normalQueue, p);
    }

    fclose(fp);
    return root;
}

void assignDoctor(BSTNode* root, Queue* normalQueue) {
    int id;
    char doctor[50];

    printf("Enter patient ID: ");
    scanf("%d", &id);

    BSTNode* p = searchBST(root, id);
    if (p) {
        printf("Enter doctor name: ");
        scanf(" %49[^\n]", doctor);
        strcpy(p->data.doctor, doctor);
        return;
    }

    QueueNode* temp = normalQueue->front;
    while (temp) {
        if (temp->data.id == id) {
            printf("Enter doctor name: ");
            scanf(" %49[^\n]", doctor);
            strcpy(temp->data.doctor, doctor);
            return;
        }
        temp = temp->next;
    }

    printf("Patient not found!\n");
}

BSTNode* treatPatient(BSTNode** root, Queue* normalQueue) {
    int id;
    printf("Enter patient ID to treat: ");
    scanf("%d", &id);

    if (searchBST(*root, id)) {
        *root = deleteBST(*root, id);
        return *root;
    }

    QueueNode* temp = normalQueue->front;
    QueueNode* prev = NULL;

    while (temp) {
        if (temp->data.id == id) {
            if (prev) prev->next = temp->next;
            else normalQueue->front = temp->next;
            if (temp == normalQueue->rear) normalQueue->rear = prev;
            free(temp);
            return *root;
        }
        prev = temp;
        temp = temp->next;
    }

    printf("Patient not found!\n");
    return *root;
}
