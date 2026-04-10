#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//  Color Codes
#define GREEN  "\033[32m"
#define RED    "\033[31m"
#define ORANGE "\033[38;5;208m"
#define CYAN   "\033[36m"
#define RESET  "\033[0m"

#define MAX_CONFIRMED 3
#define MAX_RAC 2
#define MAX_WAITING 2

// Passenger structure
typedef struct Passenger {
    int id;
    char name[50];
    int age;
    struct Passenger* next;
} Passenger;

// Global variables
Passenger* confirmedHead = NULL;

Passenger* racQueue[MAX_RAC];
int racFront = 0, racRear = -1, racCount = 0;

Passenger* waitQueue[MAX_WAITING];
int waitFront = 0, waitRear = -1, waitCount = 0;

int globalID = 1;

// Generate ID
int generateID() {
    return globalID++;
}

// Add to confirmed list
void addToConfirmed(Passenger* p) {
    p->next = confirmedHead;
    confirmedHead = p;
}

// Count confirmed
int countConfirmed() {
    int count = 0;
    Passenger* temp = confirmedHead;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

// Book ticket
void bookTicket() {
    Passenger* p = (Passenger*)malloc(sizeof(Passenger));

    p->id = generateID();

    printf(CYAN "\nEnter name: " RESET);
    scanf("%s", p->name);

    printf(CYAN "Enter age: " RESET);
    scanf("%d", &p->age);

    p->next = NULL;

    printf(CYAN "\n=========== TICKET STATUS ===========\n" RESET);
    printf("Passenger: %s | Age: %d\n", p->name, p->age);

    if (p->age >= 60 && countConfirmed() < MAX_CONFIRMED) {
        addToConfirmed(p);
        printf(GREEN "Status: CNF (Senior Citizen Priority)\n" RESET);
    }
    else if (countConfirmed() < MAX_CONFIRMED) {
        addToConfirmed(p);
        printf(GREEN "Status: CNF (Confirmed)\n" RESET);
    }
    else if (racCount < MAX_RAC) {
        racRear = (racRear + 1) % MAX_RAC;
        racQueue[racRear] = p;
        racCount++;
        printf(ORANGE "Status: RAC (Reservation Against Cancellation)\n" RESET);
    }
    else if (waitCount < MAX_WAITING) {
        waitRear = (waitRear + 1) % MAX_WAITING;
        waitQueue[waitRear] = p;
        waitCount++;
        printf(RED "Status: WL (Waiting List)\n" RESET);
    }
    else {
        printf(RED "No tickets available\n" RESET);
        free(p);
    }

    printf(CYAN "====================================\n" RESET);
}

// Cancel ticket
void cancelTicket(int id) {
    Passenger *temp = confirmedHead, *prev = NULL;

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf(RED "\nPassenger not found\n" RESET);
        return;
    }

    if (prev == NULL)
        confirmedHead = temp->next;
    else
        prev->next = temp->next;

    free(temp);
    printf(RED "\n✔ Ticket Cancelled\n" RESET);

    if (racCount > 0) {
        Passenger* p = racQueue[racFront];
        racFront = (racFront + 1) % MAX_RAC;
        racCount--;

        addToConfirmed(p);
        printf(GREEN "RAC → CNF\n" RESET);

        if (waitCount > 0) {
            Passenger* wp = waitQueue[waitFront];
            waitFront = (waitFront + 1) % MAX_WAITING;
            waitCount--;

            racRear = (racRear + 1) % MAX_RAC;
            racQueue[racRear] = wp;
            racCount++;

            printf(ORANGE "WL → RAC\n" RESET);
        }
    }
}

// Search passenger
void searchPassenger(int id) {
    Passenger* temp = confirmedHead;

    while (temp != NULL) {
        if (temp->id == id) {
            printf(GREEN "\n✔ Found in CNF: %s\n" RESET, temp->name);
            return;
        }
        temp = temp->next;
    }

    printf(RED "\nPassenger not found in CNF\n" RESET);
}

// Display function 
void display() {
    Passenger* temp;

    printf(CYAN "\n=========== PASSENGER STATUS ===========\n" RESET);

    // CNF
    printf(GREEN "\n CONFIRMED (CNF):\n" RESET);
    temp = confirmedHead;
    while (temp != NULL) {
        printf(GREEN "ID:%d | Name:%-10s | Age:%d | Status: CNF\n" RESET,
               temp->id, temp->name, temp->age);
        temp = temp->next;
    }

    // RAC
    printf(ORANGE "\n RAC:\n" RESET);
    for (int i = 0; i < racCount; i++) {
        int idx = (racFront + i) % MAX_RAC;
        printf(ORANGE "ID:%d | Name:%-10s | Status: RAC\n" RESET,
               racQueue[idx]->id, racQueue[idx]->name);
    }

    // WL
    printf(RED "\n WAITING (WL):\n" RESET);
    for (int i = 0; i < waitCount; i++) {
        int idx = (waitFront + i) % MAX_WAITING;
        printf(RED "ID:%d | Name:%-10s | Status: WL\n" RESET,
               waitQueue[idx]->id, waitQueue[idx]->name);
    }

    printf(CYAN "=======================================\n" RESET);
}

// Main
int main() {
    int choice, id;

    while (1) {
        printf(CYAN "\n===== 🚆 RAILWAY SYSTEM MENU =====\n" RESET);
        printf("1. Book Ticket\n2. Cancel Ticket\n3. Search\n4. Display\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: bookTicket(); break;
            case 2:
                printf("Enter ID to cancel: ");
                scanf("%d", &id);
                cancelTicket(id);
                break;
            case 3:
                printf("Enter ID to search: ");
                scanf("%d", &id);
                searchPassenger(id);
                break;
            case 4: display(); break;
            case 5: exit(0);
        }
    }
}