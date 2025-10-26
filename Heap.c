// Implement all the functions from Heap.h in this file. In addition, you are allowed to create any helper functions as well if you need to do so.

#include "Heap.h"

// Helper function to swap two Person elements
void swap(Person *a, Person *b) {
    Person temp = *a;
    *a = *b;
    *b = temp;
}


/////.
/////
//INitialize (Mostly good but still some to change balls)
////
/////
Heap* initializeHeap(Person* arr, int capacity, int size) {

	struct Heap* heap;
	heap =malloc(sizeof(Heap));
    	//null check!!
    	
	if(heap==NULL ){
		return NULL;
	}
	//capacity will be amount of people. so for the array, allocate enough for ppl*capcity
	int space_needed= sizeof(Person) *capacity;
    	heap->arr=malloc(space_needed);
    	
    	//Null chekc !!
    	if(heap->arr==NULL){
    		free(heap);
    		return NULL;
    	}

    	//update heap struct
    	heap->size=size;
    	//now gonna need to fill the arr
	int counter = 0;
	while(counter< size){
    		heap->arr[counter]=arr[counter ];
    		counter+=1;
	}
	counter=0;//reset
	
	heap->capacity=capacity;
	
	//now need to build max heap. the heapify code is 
	///in another func so just need to call it
	//to build max heap, start at the bottonm->working upward
	//from the parent of the last node
	
	for (int i=(size/2)-1; i>=0;i--) {
		heapify(heap, i);
	}
	return heap;
}



void destructHeap(Heap** h)
{
    free((*h)->arr);
    free(*h);
    
    //NULL THE POINTER
    *h = NULL;
}






//HEAPIFY UNFINISHED!!!
void heapify(Heap* h, int i) {
    int largest = i;
    int l = left(i);
    int r = right(i);

    if (l < h->size && h->arr[l].age > h->arr[largest].age) {
        largest = l;
    }

    if (r < h->size && h->arr[r].age > h->arr[largest].age) {
        largest = r;
    }

    if (largest != i) {
        swap(&(h->arr[i]), &(h->arr[largest]));
        heapify(h, largest);
    }
}





// good untest
int parent(int i){
    return (i-1)/2;
}

// good untest
int left(int i){
    return (2*i +1);
}

// good untest
int right(int i){
    return (2*i +2);
}

// good untest
void printHeap(Heap* h) {
    for (int i = 0; i < h->size; i++) {
        printf("Name: %s, Age: %d\n", h->arr[i].name, h->arr[i].age);
    }
}

// good untest
int len(Heap* h) {
    return h->size;
}

// good untest
int size(Heap* h){
    return h->capacity;
}



//main to test

int main() {
    // Test with an empty heap
    Heap* emptyHeap = initializeHeap(NULL, 10, 0);
    printf("Empty heap (should print nothing):\n");
    printHeap(emptyHeap);
    destructHeap(&emptyHeap);

    // Test with a single element
    Person singlePerson = {30, "Single", "economy", "A,B"};
    Heap* singleHeap = initializeHeap(&singlePerson, 10, 1);
    printf("\nSingle element heap:\n");
    printHeap(singleHeap);
    destructHeap(&singleHeap);

    // Test with multiple elements
    Person people[] = {
        {25, "John", "economy", "B,C"},
        {29, "Jane", "business", "C"},
        {65, "Alice", "business", "A,B,C"},
        {15, "Bob", "economy", "A,B"},
        {32, "Charlie", "economy", "B,C,D"}
    };
    int numPeople = sizeof(people) / sizeof(people[0]);
    Heap* peopleHeap = initializeHeap(people, 10, numPeople);
    printf("\nMultiple elements heap:\n");
    printHeap(peopleHeap);
    destructHeap(&peopleHeap);

    // Test with full capacity
    Person morePeople[10];
    for (int i = 0; i < 10; ++i) {
        morePeople[i].age = 20 + i;
        morePeople[i].name = "Person";
        morePeople[i].type = "economy";
        morePeople[i].destinations = "A,B,C,D,E,F,G,H,I,J";
    }
    Heap* fullHeap = initializeHeap(morePeople, 10, 10);
    printf("\nFull capacity heap:\n");
    printHeap(fullHeap);
    destructHeap(&fullHeap);

    // Test with duplicate ages
    Person duplicateAges[] = {
        {25, "John", "economy", "B,C"},
        {25, "Doe", "economy", "C,D"},
        {25, "Jane", "business", "A,B"}
    };
    int numDuplicates = sizeof(duplicateAges) / sizeof(duplicateAges[0]);
    Heap* duplicateHeap = initializeHeap(duplicateAges, 10, numDuplicates);
    printf("\nHeap with duplicate ages:\n");
    printHeap(duplicateHeap);
    destructHeap(&duplicateHeap);

    return 0;
}



