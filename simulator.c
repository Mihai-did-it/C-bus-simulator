///Implement the simulator here for the buses.
//
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Heap.h"
#include "PriorityQueue.h"

#define MAX_STOPS 26
#define MAX_BUSES 10
#define MAX_PASSENGERS 100
#define MAX_NAME_LENGTH 50
#define MAX_STOP_NAME_LENGTH 2
#define MAX_TICKET_TYPE_LENGTH 10
#define MAX_BUS_NAME_LENGTH 10
#define MAX_DESTINATIONS_LENGTH 100






typedef struct {
    char name[MAX_NAME_LENGTH];
    char destinations[MAX_DESTINATIONS_LENGTH];
    int age;
    char type[MAX_TICKET_TYPE_LENGTH];
} Passenger;

typedef struct {
    char name[MAX_BUS_NAME_LENGTH];
    int businessSeats;
    int economySeats;
    char route[MAX_STOPS];
    int numPassengers;
    Passenger passengers[MAX_PASSENGERS];
} Bus;

typedef struct {
    char stopName[MAX_STOP_NAME_LENGTH];
    Heap *businessClassQueue;
    Heap *economyClassQueue;
} Stop;



int isEmpty(Heap *heap) {
    return heap->size == 0;
}

Bus buses[MAX_BUSES];
int numBuses = 0;
Stop stops[MAX_STOPS];
int numStops = 0;

void readBusConfig(const char* filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening bus configuration file");
        exit(1);
    }

    char stopsLine[MAX_STOPS * MAX_STOP_NAME_LENGTH];
    fgets(stopsLine, sizeof(stopsLine), file);
    char *token = strtok(stopsLine, ",");
    while (token != NULL && numStops < MAX_STOPS) {
        strncpy(stops[numStops].stopName, token, MAX_STOP_NAME_LENGTH);
        stops[numStops].businessClassQueue = initializeHeap(NULL, MAX_PASSENGERS, 0);
        stops[numStops].economyClassQueue = initializeHeap(NULL, MAX_PASSENGERS, 0);
        numStops++;
        token = strtok(NULL, ",");
    }

    fscanf(file, "%d\n", &numBuses);
    for (int i = 0; i < numBuses; i++) {
        fscanf(file, "%[^|]|%d,%d|%s\n", buses[i].name, &buses[i].businessSeats, &buses[i].economySeats, buses[i].route);
        
        printf("Bus %s route: %s\n", buses[i].name, buses[i].route);
        buses[i].numPassengers = 0;
    }
    
    printf("Read %d buses and %d stops from config.\n", numBuses, numStops);

    fclose(file);
}

void readStopFiles() {
    for (int i = 0; i < numStops; i++) {
        char filename[256];
        sprintf(filename, "stop%c.in", stops[i].stopName[0]);
        FILE *file = fopen(filename, "r");
        if (!file) {
            perror("Error opening stop file");
            continue;
        }

        char line[MAX_NAME_LENGTH + MAX_DESTINATIONS_LENGTH + MAX_TICKET_TYPE_LENGTH + 10];
        while (fgets(line, sizeof(line), file)) {
            Person person;
            char name[MAX_NAME_LENGTH], destinations[MAX_DESTINATIONS_LENGTH], type[MAX_TICKET_TYPE_LENGTH];
            sscanf(line, "%[^|]|%[^|]|%d|%s", name, destinations, &person.age, type);

            person.name = strdup(name); // Allocate and copy
            person.destinations = strdup(destinations); // Allocate and copy
            person.type = strdup(type); // Allocate and copy

            if (strcmp(type, "business") == 0) {
                insert(stops[i].businessClassQueue, &person);
            } else {
                insert(stops[i].economyClassQueue, &person);
            }
            printf("Read passenger: %s, Age: %d, Type: %s, Destinations: %s\n", person.name, person.age, person.type, person.destinations);
        }
        fclose(file);
    }
}



void loadPassengers(Stop* stop, Bus* bus) {
    // Load business class passengers
    while (bus->businessSeats > 0 && stop->businessClassQueue->size > 0) {
        Person *person = (Person*)extractMax(stop->businessClassQueue);

        // Convert Person to Passenger
        Passenger p;
        strcpy(p.name, person->name);
        strcpy(p.destinations, person->destinations);
        p.age = person->age;
        strcpy(p.type, person->type);

        if (strchr(bus->route, p.destinations[0]) != NULL) {
            bus->passengers[bus->numPassengers++] = p;
            bus->businessSeats--;
            printf("Loading passenger: %s onto bus: %s\n", p.name, bus->name);
        }
    }

    // Load economy class passengers
    while (bus->economySeats > 0 && stop->economyClassQueue->size > 0) {
        Person *person = (Person*)extractMax(stop->economyClassQueue);

        // Convert Person to Passenger
        Passenger p;
        strcpy(p.name, person->name);
        strcpy(p.destinations, person->destinations);
        p.age = person->age;
        strcpy(p.type, person->type);

        if (strchr(bus->route, p.destinations[0]) != NULL) {
            bus->passengers[bus->numPassengers++] = p;
            bus->economySeats--;
            printf("Loading passenger: %s onto bus: %s\n", p.name, bus->name);
        }
    }
}


void dropOffPassengers(Bus* bus, const char currentStop) {
    int i = 0;
    while (i < bus->numPassengers) {
        if (bus->passengers[i].destinations[0] == currentStop) {
            printf("Dropping off passenger: %s from bus: %s\n", bus->passengers[i].name, bus->name);

            // Shift remaining passengers forward in the array
            for (int j = i; j < bus->numPassengers - 1; j++) {
                bus->passengers[j] = bus->passengers[j + 1];
            }
            bus->numPassengers--;

            // Adjust seat count based on ticket type
            if (strcmp(bus->passengers[i].type, "business") == 0) {
                bus->businessSeats++;
            } else {
                bus->economySeats++;
            }
        } else {
            i++;
        }
    }
}
void writeBusState(const Bus* bus, int timestamp) {
    char filename[15]; // Format: "BusX.out"
    sprintf(filename, "%s.out", bus->name);
    FILE *file = fopen(filename, "a");
    if (!file) {
        perror("Error opening bus state file");
        return;
    }

    fprintf(file, "%d|", timestamp);
    if (bus->numPassengers == 0) {
        fprintf(file, "Empty");
    } else {
        for (int i = 0; i < bus->numPassengers; i++) {
            fprintf(file, "%s(%s) ", bus->passengers[i].name, bus->passengers[i].type);
        }
    }
    fprintf(file, "\n");
    fclose(file);
    printf("Writing state for bus: %s at timestamp: %d\n", bus->name, timestamp);
    
}

void simulate() {
    int timestamp = 0;
    while (1) {
        printf("Simulation Timestamp: %d\n", timestamp);
        int allBusesEmpty = 1;
        for (int i = 0; i < numBuses; i++) {
            char currentStop = buses[i].route[timestamp % strlen(buses[i].route)];
            printf("Bus %s at stop %c\n", buses[i].name, currentStop);

            dropOffPassengers(&buses[i], currentStop);

            // Iterate over stops and load passengers if the current stop matches
            for (int j = 0; j < numStops; j++) {
                if (stops[j].stopName[0] == currentStop) {
                    loadPassengers(&stops[j], &buses[i]);
                }
            }
            
            writeBusState(&buses[i], timestamp);
            printf("Bus %s has %d passengers after timestamp %d\n", buses[i].name, buses[i].numPassengers, timestamp);

            if (buses[i].numPassengers > 0) {
                allBusesEmpty = 0;
            }
        }
        if (allBusesEmpty) {
            break;
        }
        timestamp++;
    }
}


int main() {
    readBusConfig("busconfig.in");
    readStopFiles();
    simulate();
    return 0;
}

