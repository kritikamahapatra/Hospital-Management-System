#include <stdio.h>
#include <stdlib.h>
#include "hospital.h"

int main() {
    int choice;

    initQueue(&normalQueue);
    emergencyRoot = loadFromCSV(&normalQueue, "patients.csv");

    while (1) {
        printf("\n1.Add 2.Discharge 3.Update 4.Report 5.Assign Doctor 6.Treat 7.Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addPatient(); break;
            case 2: dischargePatient(); break;
            case 3: updatePatientStatus(); break;
            case 4: generateReport(); break;
            case 5: assignDoctor(emergencyRoot, &normalQueue); break;
            case 6: emergencyRoot = treatPatient(&emergencyRoot, &normalQueue); break;
            case 7:
                saveToCSV(emergencyRoot, &normalQueue, "patients.csv");
                exit(0);
            default: printf("Invalid choice\n");
        }
    }
}
