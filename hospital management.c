#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Patient structure
struct Patient {
    int id;
    char name[50];
    int age;
    int priority;
    struct Patient *next;
};

struct Patient *head = NULL;

// Circular Queue
int queue[5];
int front = -1, rear = -1;

// Priority Queue
struct Patient pq[50];
int pqCount = 0;

// Function to add patient record using Linked List
void addPatient() {
    struct Patient *newPatient;
    newPatient = (struct Patient*)malloc(sizeof(struct Patient));

    printf("\nEnter Patient ID: ");
    scanf("%d", &newPatient->id);

    printf("Enter Patient Name: ");
    scanf("%s", newPatient->name);

    printf("Enter Age: ");
    scanf("%d", &newPatient->age);

    newPatient->next = head;
    head = newPatient;

    printf("\nPatient record added successfully!\n");
}

// Function to display patient records
void displayPatients() {
    struct Patient *temp = head;

    if (temp == NULL) {
        printf("\nNo patient records found!\n");
        return;
    }

    printf("\n--- Patient Records ---\n");

    while (temp != NULL) {
        printf("ID: %d | Name: %s | Age: %d\n",
               temp->id, temp->name, temp->age);
        temp = temp->next;
    }
}

// Function to add patient in Priority Queue
void addEmergency() {
    int priority;
    
    if (pqCount == 50) {
        printf("\nPriority Queue is full!\n");
        return;
    }

    printf("\nEnter Priority (1=Critical, 2=Serious, 3=Normal): ");
    scanf("%d", &priority);

    if (priority < 1 || priority > 3) {
        printf("\nInvalid priority!\n");
        return;
    }

    pq[pqCount].priority = priority;

    printf("Enter Patient ID: ");
    scanf("%d", &pq[pqCount].id);

    printf("Enter Patient Name: ");
    scanf("%s", pq[pqCount].name);

    pqCount++;

    printf("\nEmergency patient added successfully!\n");
}

// Function to treat highest priority patient
void treatPatient() {
    int i, pos = 0;

    if (pqCount == 0) {
        printf("\nNo emergency patients!\n");
        return;
    }

    for (i = 1; i < pqCount; i++) {
        if (pq[i].priority < pq[pos].priority) {
            pos = i;
        }
    }

    printf("\nPatient Treated:\n");
    printf("ID: %d\n", pq[pos].id);
    printf("Name: %s\n", pq[pos].name);

    for (i = pos; i < pqCount - 1; i++) {
        pq[i] = pq[i + 1];
    }

    pqCount--;
}

// Function to add patient in Circular Queue
void addWaiting() {
    int value;

    if ((rear + 1) % 5 == front) {
        printf("\nWaiting Queue is full!\n");
        return;
    }

    printf("\nEnter Patient ID: ");
    scanf("%d", &value);

    if (front == -1) {
        front = 0;
    }

    rear = (rear + 1) % 5;
    queue[rear] = value;

    printf("\nPatient added to waiting queue!\n");
}

// Function to remove patient from Circular Queue
void removeWaiting() {
    if (front == -1) {
        printf("\nWaiting Queue is empty!\n");
        return;
    }

    printf("\nPatient ID %d removed from waiting queue.\n",
           queue[front]);

    if (front == rear) {
        front = rear = -1;
    } else {
        front = (front + 1) % 5;
    }
}

// Main Function
int main() {
    int choice;

    do {
        printf("\n===== HOSPITAL EMERGENCY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Patient Record (Linked List)\n");
        printf("2. Display Patient Records\n");
        printf("3. Add Emergency Patient (Priority Queue)\n");
        printf("4. Treat Emergency Patient\n");
        printf("5. Add Patient to Waiting Queue (Circular Queue)\n");
        printf("6. Remove Patient from Waiting Queue\n");
        printf("7. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addPatient();
                break;

            case 2:
                displayPatients();
                break;

            case 3:
                addEmergency();
                break;

            case 4:
                treatPatient();
                break;

            case 5:
                addWaiting();
                break;

            case 6:
                removeWaiting();
                break;

            case 7:
                printf("\nThank you for using Hospital Management System!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 7);

    return 0;
}
