#ifndef HOSPITAL_H
#define HOSPITAL_H

#include "bst.h"
#include "queue.h"

extern BSTNode* emergencyRoot;
extern Queue normalQueue;

void addPatient();
void dischargePatient();
void updatePatientStatus();
void generateReport();

#endif
