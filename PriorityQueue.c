#include "Heap.h"
#include "PriorityQueue.h"

// returns the oldest person in the PQ, without removing that person from the PQ.
Person* getMax(Heap* heap){
    //oldest already sorted in max heap
    return &(heap->arr[0]);
}

// returns the oldest person in the PQ, and removes them from the PQ.
Person* extractMax(Heap* heap){
    //so call get max (store the oldest)
    
    Person* maxPerson = getMax(heap); //THIS IS JUST THE MEMORY LOC!!! OF FIRST element
    //so if i take out this element it will still point to the index 0
    //so temp store it
    
    Person* removedPerson = malloc(sizeof(Person));
    
    *removedPerson = *maxPerson;
    //so now move the last element to the root
    //once at the root the heap can reorganize from the top
    //-1 from the heap size to kill the duplicate
    
    heap->arr[0] = heap->arr[heap->size - 1];
    heap->size = heap->size-1; ///this will remove the dup
    heapify(heap,0);
    
    return removedPerson;
    
}

// inserts the person into the PQ
void insert(Heap* heap, Person* person){
    //now add person to end
    heap->arr[heap->size] = *person;
    heap->size+=1;
    
    int i= heap->size - 1;
    while (i > 0 && heap->arr[(i - 1) / 2].age < heap->arr[i].age) {
        swap(&heap->arr[i], &heap->arr[(i - 1) / 2]);
        i = (i-1)/ 2;
    }
    
    
}

// Updates the age of the person at index, index, in the PQ, to new_priority
void increasePriority(Heap* heap, int index, int new_priority){
        heap->arr[index]->age = new_priority;
        while (index > 0 && heap->arr[(index - 1) / 2].age < heap->arr[index].age){
            swap(&heap->arr[index], &heap->arr[(index - 1) / 2]);
            index = (index-1)/ 2;
        }
        
}
