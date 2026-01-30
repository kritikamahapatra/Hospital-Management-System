#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hospital.h"
#include "queue.h"

BSTNode* emergencyRoot = NULL;
Queue normalQueue;

void addPatient() {
    Patient p;

    printf("Enter ID: ");
    scanf("%d", &p.id);
    printf("Enter Name: ");
    scanf(" %49[^\n]", p.name);
    printf("Enter Age: ");
    scanf("%d", &p.age);
    printf("Enter Disease: ");
    scanf(" %49[^\n]", p.disease);
    printf("Enter Priority (1-5): ");
    scanf("%d", &p.priority);

    strcpy(p.doctor, "Not Assigned");

    if (p.priority == 1)
        emergencyRoot = insertBST(emergencyRoot, p);
    else
        enqueue(&normalQueue, p);
}

void dischargePatient() {
    int id;
    printf("Enter ID to discharge: ");
    scanf("%d", &id);

    if (searchBST(emergencyRoot, id)) {
        emergencyRoot = deleteBST(emergencyRoot, id);
        return;
    }

    QueueNode* temp = normalQueue.front;
    QueueNode* prev = NULL;

    while (temp) {
        if (temp->data.id == id) {
            if (prev) prev->next = temp->next;
            else normalQueue.front = temp->next;
            if (temp == normalQueue.rear) normalQueue.rear = prev;
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    printf("Patient not found!\n");
}

void updatePatientStatus() {
    int id, priority;
    printf("Enter ID: ");
    scanf("%d", &id);
    printf("Enter new priority: ");
    scanf("%d", &priority);

    BSTNode* p = searchBST(emergencyRoot, id);
    if (p && priority != 1) {
        Patient temp = p->data;
        temp.priority = priority;
        emergencyRoot = deleteBST(emergencyRoot, id);
        enqueue(&normalQueue, temp);
        return;
    }

    printf("Update complete.\n");
}

void generateReport() {
    printf("\n--- Emergency Patients ---\n");
    inorderBST(emergencyRoot);

    printf("\n--- Normal Patients ---\n");
    QueueNode* temp = normalQueue.front;
    while (temp) {
        Patient p = temp->data;
        printf("ID:%d | Name:%s | Priority:%d\n",
               p.id, p.name, p.priority);
        temp = temp->next;
    }
}
