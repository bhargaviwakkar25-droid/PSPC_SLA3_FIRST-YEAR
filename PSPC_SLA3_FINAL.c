#include <stdio.h>
#include <string.h>
#include "struct.h"
Patient patients[MAX];
Appointment appointments[MAX];
Blood blood[4] = {{"A+",10},{"B+",8},{"O+",15},{"AB+",5}};
Supply supply[3] = {{"Bandage",50},{"Gloves",100},{"Syringes",80}};
Bill bills[MAX];
int tp = 0, ta = 0, tb = 0;
/* -------- Helper -------- */
int findPatient(int id) {
    for (int i = 0; i < tp; i++) {
        if (patients[i].id == id)
            return i;
    }
    return 0;
}
/* -------- Register Patient -------- */
void registerPatient() {
    Patient p;
    p.id = tp + 1;
    printf("\n--- Register Patient ---\n");
    printf("Name    : "); scanf(" %[^\n]", p.name);
    printf("Age     : "); scanf("%d", &p.age);
    printf("Problem : "); scanf(" %[^\n]", p.problem);
    patients[tp++] = p;
    printf("Registered Successfully! Patient ID: %d\n", p.id);
}
/* -------- Book Appointment -------- */
void bookAppointment() {
    int pid, choice, index;
    char *docs[] = {
        "Dr. Sharma  - General",
        "Dr. Mehta   - Cardiology",
        "Dr. Rao     - Orthopedics"
    };
    printf("\n--- Book Appointment ---\n");
    printf("Patient ID: ");
    scanf("%d", &pid);
    index = findPatient(pid);
    if (index == -1) {
        printf("Patient not found!\n");
        return;
    }
    printf("Hello, %s!\n", patients[index].name);
    printf("\nSelect Doctor:\n");
    printf("  1. %s\n  2. %s\n  3. %s\n", docs[0], docs[1], docs[2]);
    printf("Choice: ");
    scanf("%d", &choice);
    if (choice < 1 || choice > 3) {
        printf("Invalid choice!\n");
        return;
    }
    Appointment a;
    a.apptId = ta + 1;
    a.patientId = pid;
    strcpy(a.doctor, docs[choice - 1]);
    printf("Time (e.g. 10:00AM): ");
    scanf(" %[^\n]", a.time);
    appointments[ta++] = a;
    printf("Appointment Booked!\n");
    printf("  ID     : %d\n", a.apptId);
    printf("  Doctor : %s\n", a.doctor);
    printf("  Time   : %s\n", a.time);
}
/* -------- Blood Bank -------- */
void bloodBank() {
    int choice, units, i;
    char grp[5];
    printf("\n--- Blood Bank ---\n");
    printf("  1. View Stock\n");
    printf("  2. Request Blood\n");
    printf("  3. Add Blood\n");
    printf("Choice: ");
    scanf("%d", &choice);
    if (choice == 1) {
        printf("\nGroup   Units\n");
        printf("----------------\n");
        for (i = 0; i < 4; i++) {
            printf("%-7s %d\n", blood[i].group, blood[i].units);
        }
        return;
    }
    printf("Blood Group : ");
    scanf(" %[^\n]", grp);
    printf("Units       : ");
    scanf("%d", &units);
    for (i = 0; i < 4; i++) {
        if (strcmp(blood[i].group, grp) == 0) {
            if (choice == 2) {
                if (blood[i].units >= units) {
                    blood[i].units -= units;
                    printf("Issued! Remaining: %d units\n", blood[i].units);
                } else {
                    printf("Not enough stock!\n");
                }
            }
            else if (choice == 3) {
                blood[i].units += units;
                printf("Added! Total: %d units\n", blood[i].units);
            }
            return;
        }
    }
    printf("Blood group not found!\n");
}
/* -------- First Aid Supply -------- */
void firstAidSupply() {
    int choice, qty, i;
    char item[30];
    printf("\n--- First Aid Supply ---\n");
    printf("  1. View Supplies\n");
    printf("  2. Use Supply\n");
    printf("  3. Restock\n");
    printf("Choice: ");
    scanf("%d", &choice);
    if (choice == 1) {
        printf("\nItem           Qty\n");
        printf("-----------------------\n");
        for (i = 0; i < 3; i++) {
            printf("%-14s %d\n", supply[i].item, supply[i].qty);
        }
        return;
    }
    printf("Item     : ");
    scanf(" %[^\n]", item);
    printf("Quantity : ");
    scanf("%d", &qty);
    for (i = 0; i < 3; i++) {
        if (strcmp(supply[i].item, item) == 0) {
            if (choice == 2) {
                if (supply[i].qty >= qty) {
                    supply[i].qty -= qty;
                    printf("Used! Remaining: %d\n", supply[i].qty);
                } else {
                    printf("Not enough stock!\n");
                }
            }
            else if (choice == 3) {
                supply[i].qty += qty;
                printf("Restocked! Total: %d\n", supply[i].qty);
            }
            return;
        }
    }
    printf("Item not found!\n");
}
/* -------- Billing -------- */
void billing() {
    int pid, choice;
    float amount;
    Bill b;
    printf("\n--- Billing ---\n");
    printf("Patient ID: ");
    scanf("%d", &pid);
    if (findPatient(pid) == -1) {
        printf("Patient not found!\n");
        return;
    }
    printf("Bill Amount (Rs.): ");
    scanf("%f", &amount);
    printf("\nPayment Method:\n");
    printf("  1. Cash\n");
    printf("  2. Card\n");
    printf("  3. UPI\n");
    printf("Choice: ");
    scanf("%d", &choice);
    b.patientId = pid;
    b.amount = amount;
    if (choice == 1) strcpy(b.status, "paid - cash");
    else if (choice == 2) strcpy(b.status, "paid - card");
    else if (choice == 3) strcpy(b.status, "paid - upi");
    else strcpy(b.status, "unpaid");
    bills[tb++] = b;
    printf("\nBill Summary:\n");
    printf("Patient ID : %d\n", b.patientId);
    printf("Amount     : Rs. %.2f\n", b.amount);
    printf("Status     : %s\n", b.status);
}
/* -------- Main -------- */
int main() {
    int choice;
    printf("\nHospital Management System\n");
    while (1) {
        printf("\n");
        printf("  1. Register Patient\n");
        printf("  2. Book Appointment\n");
        printf("  3. Blood Bank\n");
        printf("  4. First Aid Supply\n");
        printf("  5. Billing\n");
        printf("  6. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerPatient();
                break;
            case 2:
                bookAppointment();
                break;
            case 3:
                bloodBank();
                break;
            case 4:
                firstAidSupply();
                break;
            case 5:
                billing();
                break;
            case 6:
                printf("\nGoodbye!\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}
