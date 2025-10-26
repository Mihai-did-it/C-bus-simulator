# Bus Transportation System Simulator

A C-based bus transportation system simulator that manages passenger boarding, unloading, and prioritization using a max heap and priority queue data structures.

## Project Overview

This program simulates a bus transportation system where multiple buses transport passengers across different stops. Passengers are prioritized based on age (older passengers have higher priority), and seat types (business vs economy). The system uses a **max heap** to implement a **Priority Queue ADT** for efficient passenger management.

## Features

- **Max Heap Implementation**: Dynamic heap with automatic capacity doubling when needed
- **Priority Queue ADT**: Manages passengers with age-based priority and FIFO tie-breaking
- **Multi-Bus Management**: Handles multiple buses operating on different routes simultaneously
- **Passenger Prioritization**: 
  - Primary: Age (older passengers first)
  - Secondary: Queue order (FIFO for same age)
  - Tertiary: Ticket type (business before economy)
- **Dynamic Routing**: Buses follow predefined routes, dropping off and picking up passengers at designated stops

## Project Structure

```
├── Heap.h                 # Heap ADT interface (max heap)
├── Heap.c                 # Heap ADT implementation
├── PriorityQueue.h        # Priority Queue ADT interface
├── PriorityQueue.c        # Priority Queue ADT implementation
├── simulator.c            # Main bus transportation simulator
├── busconfig.in           # Bus configuration file
├── stopA.in               # Passengers at Stop A
├── stopB.in               # Passengers at Stop B
├── stopC.in               # Passengers at Stop C
├── Makefile               # Compilation configuration
├── instructions.txt       # Full project specifications
└── README.md              # This file
```

## Input Files

### Bus Configuration (`busconfig.in`)
```
A,B,C,D,E,F,G,H
2
Bus1|10,15|A|ABCD
Bus2|5,10|A|ACD
```
- Line 1: Available stops
- Line 2: Number of buses
- Following lines: Bus details (name|business_seats,economy_seats|start_stop|route)

### Stop Files (`stopX.in`)
```
John|B,C|25|economy
Jane|C|29|business
```
- Name | Destinations (comma-separated) | Age | Ticket Type (economy/business)

## Output Files

Generated output files for each bus (e.g., `Bus1.out`):
```
0|Empty
1|Jane(business) John(economy)
2|Jane(business)
```
- Timestamp | Passenger list (sorted by priority: business age-desc, then economy age-desc)

## Building & Running

### Compile
```bash
make
```

### Run
```bash
./prog2 < busconfig.in
```

### Clean
```bash
make clean
```

### Memory Check (with valgrind)
```bash
make check
```

## Algorithm Overview

1. **Initialization**: Read bus configuration and passenger data from input files
2. **Simulation Loop**: For each timestamp:
   - Each bus advances to its next stop
   - If at a designated stop:
     - **Unload**: Drop off passengers whose destination matches current stop
     - **Load**: Board passengers based on priority (age + queue order)
     - **Output**: Write current bus state to output file
3. **Termination**: Simulation ends when all passengers reach their destinations

## Key Data Structures

### Max Heap
- Dynamic array-based implementation
- Auto-doubles capacity when full
- Used to implement priority queue

### Priority Queue
- Two queues per stop (business & economy)
- Maintains age-based priority ordering
- Supports enqueue and dequeue operations

### Bus
- Tracks current location, passengers, available seats
- Maintains route stops and passenger lists

## Design Notes

- **Priority System**: Higher age = higher priority in max heap
- **Capacity Management**: Heap dynamically expands when needed; shrinking is optional
- **Bus Routing**: Buses cycle through routes and return to starting stop
- **Passenger Queue Management**: When bus can't accommodate all high-priority passengers (due to route mismatch), lower-priority passengers are temporarily held in a separate queue

## Compilation Flags

- Standard: C99 (`-std=c99`)
- Memory checking available with valgrind



