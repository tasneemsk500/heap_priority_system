/* COP 3502C PA6
This program is written by: Tasneem Shahnewaz Khan */

#define _CRT_SECURE_NO_WARNINGS // for vs code users
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//#include "leak_detector_c.h"

// From the assignment
/* ---------- Global Modes ---------- */
// If you don’t know enumeration in C, I have added an example to the end of this document for typedef enum
typedef enum
{
    MODE_ADOPTION = 0, /* Max-heap by adoption_key (higher is better) */
    MODE_TRIAGE = 1    /* Min-heap by triage_key (lower is more urgent)*/
} Mode;

/* ---------- Core Cat Record ---------- */
typedef struct Cat
{
    char *name;       /* dynamically allocated, unique string (<= 25 chars + '\0') */
    char *breed;      /* dynamically allocated string */
    int age;          /* years */
    int friendliness; /* 0..100 */
    int health;       /* 0..100 (higher means healthier) */
    int arrival_id;   /* strictly increasing when ADDed */
    int quarantine;   /* 0 or 1 (1 => cannot be adopted) */
    double key;       /* cached priority value for the **active** mode */
} Cat;

/* ---------- Array-Based Binary Heap of Cat* ---------- */
typedef struct
{
    Cat **arr;    /* array of Cat* implementing the heap */
    int size;     /* current number of elements */
    int capacity; /* allocated capacity */
    Mode mode;    /* controls comparator semantics (minheap/maxheap)*/
} CatHeap;

/* ---------- Global Shelter State ---------- */
typedef struct
{
    Mode mode;            /* MODE_ADOPTION or MODE_TRIAGE */
    char *featured_breed; /* NULL => none; else dynamically allocated breed string*/
    double alpha;         /* multiplier for featured breed (>= 1.0; default 1.0)*/
    int next_arrival_id;  /* increments on each ADD */
    CatHeap heap;         /* priority structure */
} Shelter;

/*
=========================================================
My made Function Protoypes start
=========================================================
*/
void defaultSetValue(Shelter *S);
int maximum(int a, int b);
int compareTo(Cat *cat1, int index1, Cat *cat2, int index2, Mode mode);
void swap(CatHeap *h, int index1, int index2);
void heapify(CatHeap *h);
void percolateDown(CatHeap *h, int index);
void percolateUp(CatHeap *h, int index);
void insert(CatHeap *h, Cat *newCat);
void freeCat(Cat *tempCat);
void freeHeap(CatHeap *h);
/*
=========================================================
My made Function Protoypes end
=========================================================
*/

// Protoypes from the assignment
int find_cat_index(const CatHeap *heap, const char *name);

double compute_adoption_key(const Cat *c, const Shelter *S);

double compute_triage_key(const Cat *c);

void recompute_all_keys_and_build(Shelter *S);

void cmd_add(Shelter *S, const char *name, const char *breed, int age, int friendl, int health);

void cmd_update(Shelter *S, const char *name, const char *field, int new_value);

void cmd_remove(Shelter *S, const char *name);

void cmd_peek(const Shelter *S);

void cmd_serve(Shelter *S);

void cmd_mode(Shelter *S, const char *mode_str);

void cmd_featured(Shelter *S, const char *breed, double alpha);

void cmd_print(const Shelter *S, int k);

int main()
{
    //atexit(report_mem_leak);

    // Possible variables
    int q;
    char tempCmd[64 + 1];
    char tempMode[64 + 1];
    char tempName[25 + 1];
    char tempBreed[64 + 1];
    int age;
    int friendliness;
    int health;
    char tempField[64 + 1];
    int value;
    double alpha;
    int k;

    //initialise
    Shelter S;
    defaultSetValue(&S);

    // Read the number of input
    scanf("%d", &q);

    // q numbver of commands
    for (int i = 0; i < q; i++)
    {
        // read the commands
        scanf("%s", tempCmd);

        // Check for mode first if any
        if (strcmp(tempCmd, "MODE") == 0)
        {
            // read which mode to set to
            scanf("%s", tempMode);
            if (strcmp(tempMode, "ADOPTION") == 0)
            {
                // Call the function
                cmd_mode(&S, "ADOPTION");
                //printf("Mode set to %s. Rebuilding priorities...\n", tempMode);
            }
            else if (strcmp(tempMode, "TRIAGE") == 0)
            {
                // Call the function
                cmd_mode(&S, "TRIAGE");
                //printf("Mode set to %s. Rebuilding priorities...\n", tempMode);
            }
            else
            {
                //Display message if none
                printf("Unknown mode %s\n", tempMode);
            }
        }
        // Check for add
        else if (strcmp(tempCmd, "ADD") == 0)
        {
            //next input format : ADD <name> <breed> <age> <friendliness> <health>
            scanf("%s %s %d %d %d", tempName, tempBreed, &age, &friendliness, &health);

            // Call the function
            cmd_add(&S, tempName, tempBreed, age, friendliness, health);
        }
        // Check for update
        else if (strcmp(tempCmd, "UPDATE") == 0)
        {
            //next input format : UPDATE <name> <FIELD> <value>
            scanf("%s %s %d", tempName, tempField, &value);

            //CAll the function
            cmd_update(&S, tempName, tempField, value);
        }
        // Check for remove
        else if (strcmp(tempCmd, "REMOVE") == 0)
        {
            //next input format : REMOVE <name>
            scanf("%s", tempName);

            //CAll the function
            cmd_remove(&S, tempName);
        }
        // Check for viewing at the top
        else if (strcmp(tempCmd, "PEEK") == 0)
        {
            //CAll the function
            cmd_peek(&S);
        }
        // Check for serving top priority cat
        else if (strcmp(tempCmd, "SERVE") == 0)
        {
            //CAll the function
            cmd_serve(&S);
        }
        // Check for featured breed
        else if (strcmp(tempCmd, "FEATURED") == 0)
        {
            //next input format : FEATURED <breed> <alpha>
            //next input format : FEATURED NONE 1.0
            scanf("%s %lf", tempBreed, &alpha);
            //call function
            cmd_featured(&S, tempBreed, alpha);
        }
        // Check for print top kth position
        else if (strcmp(tempCmd, "PRINT") == 0)
        {
            //next input format : PRINT <k>
            scanf("%d", &k);

            //call the function
            cmd_print(&S, k);
        }
        // Check for quit
        else if (strcmp(tempCmd, "QUIT") == 0)
        {
            break;
        }
    }

    //free the remaining memory
    freeHeap(&S.heap);

    //free breed only if it's not null
    if(S.featured_breed != NULL)
    {
        free(S.featured_breed);
    }

    return 0;
}

/*
=========================================================
Function definitions start
=========================================================
*/
//initialise everything to default
void defaultSetValue(Shelter *S)
{
    //Set up the heap
    S->heap.arr = (Cat **)malloc(5001 * sizeof(Cat*));
    S->heap.size = 0;
    S->heap.capacity = 5000;
    S->heap.mode = MODE_ADOPTION;

    //Set up te shelter
    S->mode = MODE_ADOPTION;
    S->featured_breed = NULL;
    S->alpha = 1.0;
    S->next_arrival_id = 0;
}
// My own max calculator
int maximum(int a, int b)
{
    // if a is the max value
    if (a > b)
    {
        return a;
    }
    // else if a is equal to b or less than b
    else
    {
        return b;
    }
}

// Compares two cats
/*We'll be using strcmp format,
where it's returned -1 if cat1 has highest priority
      it's returned  0 of both equal (however tie breaker must be implemented using lexi. smaller name to smaller id)
      else returned  1 if cat2 has highest priority
*/
int compareTo(Cat *cat1, int index1, Cat *cat2, int index2, Mode mode)
{
    // If the heap is in aoption mode, it's a max heap
    if (mode == MODE_ADOPTION)
    {
        // find the max children or the highest key
        // check if cat1 is highest
        if (cat1->key > cat2->key)
        {
            // cat1 has highest priority
            //return index1;
            return -1;
        }

        // Check if cat2 is highest
        if (cat2->key > cat1->key)
        {
            // cat2 has highest priority
            //return index2;
            return 1;
        }
    }
    // If the heap is in triage mode, it's a min heap
    else if (mode == MODE_TRIAGE)
    {
        // find the min children or the lowest key
        // check if cat1 is lowest
        if (cat1->key < cat2->key)
        {
            // cat1 has highest priority
            //return index1;
            return -1;
        }

        // Check if cat2 is lowest
        if (cat2->key < cat1->key)
        {
            // cat2 has highest priority
            //return index2;
            return 1;
        }
    }

    // if it comes here then they both must be equal regardless of the mode
    // Check if cat1 comes first alphabetically or smaller name
    if (strcmp(cat1->name, cat2->name) < 0)
    {
        // cat1 has highest priority
        //return index1;
        return -1;
    }
    // Check if cat1=2 comes first alphabetically or smaller name
    else if (strcmp(cat1->name, cat2->name) > 0)
    {
        // cat2 has highest priority
        //return index2;
        return 1;
    }

    // if it comes here then names are same
    // Check if cat1 has smaller id
    if (cat1->arrival_id < cat2->arrival_id)
    {
        // cat1 has highest priority
        //return index1;
        return -1;
    }
    // Check if cat2 has smaller id
    else if (cat2->arrival_id < cat1->arrival_id)
    {
        // cat2 has highest priority
        //return index2;
        return 1;
    }

    // Last resort that it hopefully doesn't come here
    return 0; // when everything equal
}

// Swaps the values stored in the heap pointed to by h in index1 and index2.
void swap(CatHeap *h, int index1, int index2)
{
    // Switch places
    Cat *temp = h->arr[index1];
    h->arr[index1] = h->arr[index2];
    h->arr[index2] = temp;
}

// h points to a heap structure that has values inside of it, but isn't yet organized into a heap and does exactly that.
void heapify(CatHeap *h)
{
    // Possible variable
    int i;

    // We form a heap by just running percolateDown on the first half of the
    // elements, in reverse order.
    for (i = h->size / 2; i > 0; i--)
    {
        percolateDown(h, i);
    }
}

// percolate down on the heap pointed to by h on the node stored in index.
void percolateDown(CatHeap *h, int index)
{
    // Possible variable
    int cmp;
    int minOrMaxIndex;

    // percolate down internal nodes.
    if ((2 * index + 1) <= h->size)
    {

        // Find the minimum or maximum value of the two children of this node depending on the active mode.
        cmp = compareTo(h->arr[2 * index], 2 * index, h->arr[2 * index + 1], 2 * index + 1, h->mode); // left, leftIndex, right, rightIndex, mode)

        if(cmp <= 0) //left child
        {
            minOrMaxIndex = 2 * index;
        }
        else
        {
            minOrMaxIndex = 2 * index + 1;
        }
        

        // check for the mode
        if (h->mode == MODE_ADOPTION) // maxheap
        {
            // check if the current index value is less than the max value found
            if (h->arr[index]->key < h->arr[minOrMaxIndex]->key)
            {
                // swap when true
                swap(h, index, minOrMaxIndex);

                // This part is recursive and allows us to continue percolating down the element in question.
                percolateDown(h, minOrMaxIndex);
            }
        }
        else if (h->mode == MODE_TRIAGE) // minheap
        {
            if (h->arr[index]->key > h->arr[minOrMaxIndex]->key)
            {
                // swap when true
                swap(h, index, minOrMaxIndex);

                // This part is recursive and allows us to continue percolating down the element in question.
                percolateDown(h, minOrMaxIndex);
            }
        }
    }

    // Case where our current element has exactly one child, a left child.
    else if (h->size == 2 * index)
    {
        // Check for the mode
        if (h->mode == MODE_ADOPTION) // maxheap case
        {
            // Here we only compare the current item to its only child.
            // Clearly, no recursive call is needed since the child of this node is a leaf.
            if (h->arr[index]->key < h->arr[2 * index]->key)
            {
                // if true then swap
                swap(h, index, 2 * index);
            }
        }
        else if (h->mode == MODE_TRIAGE) // minheap case
        {
            // Here we only compare the current item to its only child.
            // Clearly, no recursive call is needed since the child of this node is a leaf.
            if (h->arr[index]->key > h->arr[2 * index]->key)
            {
                // if true then swap
                swap(h, index, 2 * index);
            }
        }
    }
}

// Runs percolate up on the heap pointed to by h on the node stored in index.
void percolateUp(CatHeap *h, int index)
{
    // Can only percolate up if the node isn't the root.
    if (index > 1)
    {
        // check for the mode
        if (h->mode == MODE_ADOPTION) // maxheap
        {
            // See if our current node is larger in value than its parent.
            if (h->arr[index / 2]->key < h->arr[index]->key)
            {
                // Move our node up one level.
                swap(h, index, index / 2);
                // See if it needs to be done again.
                percolateUp(h, index / 2);
            }
        }
        else if (h->mode == MODE_TRIAGE) // minheap
        {
            // See if our current node is smaller in value than its parent.
            if (h->arr[index / 2]->key > h->arr[index]->key)
            {
                // Move our node up one level.
                swap(h, index, index / 2);
                // See if it needs to be done again.
                percolateUp(h, index / 2);
            }
        }
    }
}

// Inserts value into the heap pointed to by h. Returns 1 if the insert was
// successful, 0 otherwise.
void insert(CatHeap *h, Cat *newCat)
{
    Cat *temp;
    Cat *throwaway;
    int i;

    // if array is full, allocate new space
    if (h->size == h->capacity)
    {
        // Allocate new space for an array.
        h->arr = (Cat **)realloc(h->arr, sizeof(Cat *) * (2 * h->capacity + 1));

        // Realloc failed so we quit.
        if (h->arr == NULL)
        {
            return;
        }

        // Double the capacity.
        h->capacity *= 2;
    }

    // Adjust all the necessary components of h, and then move the inserted
    // item into its appropriate location.
    h->size++;
    h->arr[h->size] = newCat;
    percolateUp(h, h->size);
}

//free individual cats
void freeCat(Cat *tempCat)
{
    //Free the cat to be deleted
    //Free members inside cat
    free(tempCat->name);
    free(tempCat->breed);

    //Free the CatHeap members
    free(tempCat); //just one node
}

//free the heap
void freeHeap(CatHeap *h)
{
    //loop through the arrray
    for (int i = 1; i <= h->size; i++)
    {
        freeCat(h->arr[i]);
    }

    //free itself
    free(h->arr);
}


// The rest functions are From the assignments

/* Returns heap index of cat with given name, or -1 if not found */
int find_cat_index(const CatHeap *heap, const char *name)
{
    // possible variable

    // Check if empty
    if (heap->size <= 0)
    {
        return -1;
    }

    // Loop through the cats
    for (int i = 1; i <= heap->size; i++) // 1 indexed and goes till and including heap-size
    {
        // Compare the names
        if (strcmp(heap->arr[i]->name, name) == 0)
        {
            return i;
        }
    }

    // if arrived here
    return -1;
}

/* Returns the current adoption-mode key for cat c using S->featured_breed and S->alpha. */
double compute_adoption_key(const Cat *c, const Shelter *S)
{
    /*
    Mode 1: Adoption (Max-Heap)
    base = 1.6 * friendliness + 1.1 * health - 0.7 * age
    mult = (breed == featured ? alpha : 1.0)
    adoption_key = base * mult + (-1e-6 * arrival_id)
    Higher is better. So, higher key ranks higher; tie‑breakers ⇒ lexicographically smaller name, then
    smaller arrival_id.
    Mode 2: Triage (Min-Heap)
    triage_key = (100-health)*2.0 + max(0, age-12)*1.0 - 0.05*friendliness
    Lower = more urgent. So, lower key ranks higher; tie‑breakers ⇒ lexicographically smaller name, then
    smaller arrival_id.
    */

    // formula from the assignment
    double base = 1.6 * c->friendliness + 1.1 * c->health - 0.7 * c->age;
    double mult = (((S->featured_breed != NULL) && (strcmp(c->breed, S->featured_breed) == 0)) ? S->alpha : 1.0); // comp the strings (breed with featured breed). Make sure the featured breed isn't none
    double adoption_key = base * mult + (-1e-6 * c->arrival_id);
    return adoption_key;
}

/* Returns the current triage-mode key for cat c. */
double compute_triage_key(const Cat *c)
{
    /*
    Mode 1: Adoption (Max-Heap)
    base = 1.6 * friendliness + 1.1 * health - 0.7 * age
    mult = (breed == featured ? alpha : 1.0)
    adoption_key = base * mult + (-1e-6 * arrival_id)
    Higher is better. So, higher key ranks higher; tie‑breakers ⇒ lexicographically smaller name, then
    smaller arrival_id.
    Mode 2: Triage (Min-Heap)
    triage_key = (100-health)*2.0 + max(0, age-12)*1.0 - 0.05*friendliness
    Lower = more urgent. So, lower key ranks higher; tie‑breakers ⇒ lexicographically smaller name, then
    smaller arrival_id.
    */

    //need to change max to maximum becsuse having an identifier issue in my system
    double triage_key = (100 - c->health) * 2.0 + maximum(0, c->age - 12) * 1.0 - 0.05 * c->friendliness;
    return triage_key;
}

/* Recomputes all keys for the active mode and rebuilds heap in O(n) using bottom-up heapify. */
void recompute_all_keys_and_build(Shelter *S)
{
    // In case if the heap is empty
    if (S->heap.size == 0)
    {
        return;
    }

    // Recalculate the value according to the current mode set
    // Go through each cats
    for (int i = 1; i <= S->heap.size; i++)
    {
        // Check which one is the current mode
        // Using the apendex given on last page

        // If Adoption
        if (S->mode == MODE_ADOPTION)
        {
            // calculate for the adoption key
            S->heap.arr[i]->key = compute_adoption_key(S->heap.arr[i], S);
        }
        // if trinage
        else if (S->mode == MODE_TRIAGE)
        {
            // calculate for the trinage key
            S->heap.arr[i]->key = compute_triage_key(S->heap.arr[i]);
        }
    }

    // Rebuild using heapify using perlocate down from bottom to top
    heapify(&S->heap);
}

/* ========== Command Handlers (I/O-Free Logic) ========== */
/* Allocates a new Cat, initializes fields, computes key for active mode,
ensures no duplicate name exists (linear scan), and inserts into the heap. */
void cmd_add(Shelter *S, const char *name, const char *breed, int age, int friendl, int health)
{
    // check if the incoming cat already exist. search linearly
    if (find_cat_index(&S->heap, name) != -1) // returns -1 if not found
    {
        printf("Name %s already exists.\n", name);
        return;
    }

    // Create a cat
    Cat *catTemp = (Cat *)malloc(sizeof(Cat));

    // Prep each cat members
    // name
    int len = strlen(name) + 1;
    catTemp->name = (char *)malloc(len * sizeof(char));
    strcpy(catTemp->name, name);

    // breed
    len = strlen(breed) + 1;
    catTemp->breed = (char *)malloc(len * sizeof(char));
    strcpy(catTemp->breed, breed);

    // age
    catTemp->age = age;

    // friendliness
    catTemp->friendliness = friendl;

    // health
    catTemp->health = health;

    catTemp->arrival_id = S->next_arrival_id;
    S->next_arrival_id++; // increment to the next one

    // Default set quarantine to 0
    catTemp->quarantine = 0;

    // Compute key according to the current mode
    if (S->mode == MODE_ADOPTION)
    {
        catTemp->key = compute_adoption_key(catTemp, S);
    }
    else if (S->mode == MODE_TRIAGE)
    {
        catTemp->key = compute_triage_key(catTemp);
    }

    // Insert into the heap
    insert(&S->heap, catTemp);

    // Display message
    printf("Added %s.\n", name);
}

/* Locate the cat by name using a linear scan of the heap array.
If found, update the requested field.
For AGE/FRIEND/HEALTH: recompute key for active mode and restore heap order.
For QUARANTINE: update the flag only (numeric key unchanged), then restore heap order. 
*/
void cmd_update(Shelter *S, const char *name, const char *field, int new_value)
{
    //possible variable
    //store the index if found else -1
    int indexFound = find_cat_index(&S->heap, name);

    // check if the incoming cat exists. search linearly
    if (indexFound == -1) // returns -1 if not found
    {
        printf("Cat %s not found.\n", name);
        return;
    }

    //if field is AGE/FRIEND/HEALTH and call for recomputation
    if(strcmp(field, "AGE") == 0)
    {
        //Assign
        S->heap.arr[indexFound]->age = new_value;
        //call for recomputation
        recompute_all_keys_and_build(S);

        //Display message
        printf("Updated %s: %s=%d. Priority adjusted.\n", name, field, new_value);
    }
    else if (strcmp(field, "FRIEND") == 0)
    {
        //Assign
        S->heap.arr[indexFound]->friendliness = new_value;
        //call for recomputation
        recompute_all_keys_and_build(S);

        //Display message
        printf("Updated %s: %s=%d. Priority adjusted.\n", name, field, new_value);
    }
    else if (strcmp(field, "HEALTH") == 0)
    {
        //Assign
        S->heap.arr[indexFound]->health = new_value;
        //call for recomputation
        recompute_all_keys_and_build(S);

        //Display message
        printf("Updated %s: %s=%d. Priority adjusted.\n", name, field, new_value);
    }
    //if it's a quarantine value, simply update
    else if (strcmp(field, "QUARANTINE") == 0)
    {
        //assign
        S->heap.arr[indexFound]->quarantine = new_value;

        //Display message
        printf("Updated %s: QUARANTINE=%d.\n", name, new_value);
    }
    //For any other field
    else
    {
        //Display message
        printf("Unknown field %s.\n", field);
    }
}

/* Locate the cat by name using a linear scan of the heap array.
Remove it from the heap, restore heap order, and free the Cat. */
void cmd_remove(Shelter *S, const char *name)
{
    //possible variable
    //store the index if found else -1
    int indexFound = find_cat_index(&S->heap, name);

    // check if the incoming cat exists. search linearly
    if (indexFound == -1) // returns -1 if not found
    {
        printf("Cat %s not found.\n", name);
        return;
    }

    //if it's here - either the found node is the only node or not
    //Temp store the to be deleted cat away
    Cat *tempCat = S->heap.arr[indexFound];

    //if it's not the the only node
    if(indexFound != S->heap.size)
    {
        //Bring the last node info at heap.size up
        S->heap.arr[indexFound] = S->heap.arr[S->heap.size];
        //update size
        S->heap.size--;

        //Recalculate the heap order
        //start from the removed position
        percolateDown(&S->heap, indexFound);
    }
    //if it's the last node
    else
    {
        //There's no other node. sumply update the size
        S->heap.size--;
    }

    //Free the cat to be deleted
    // //Free members inside cat
    // free(tempCat->name);
    // free(tempCat->breed);
    // //Free the CatHeap members
    // free(tempCat); //just one node
    freeCat(tempCat);

    //Display message
    printf("Removed %s.\n", name);
}

/* Prints the current top cat for the active mode (does not modify heap). */
void cmd_peek(const Shelter *S)
{
    //possible variable

    // check if the heap is empty
    if (S->heap.size == 0)
    {
        printf("No cats available.\n");
        return;
    }

    //if it's here, there a heap
    //check for current mode
    if(S->mode == MODE_ADOPTION)
    {
        printf("Top[ADOPTION]: [ADOPTION] (key=%.2f, name=%s, breed=%s, age=%d, friend=%d, health=%d)\n", S->heap.arr[1]->key, S->heap.arr[1]->name, S->heap.arr[1]->breed, S->heap.arr[1]->age, S->heap.arr[1]->friendliness, S->heap.arr[1]->health);
    }
    else if (S->mode == MODE_TRIAGE)
    {
        printf("Top[TRIAGE]: [TRIAGE] (key=%.2f, name=%s, breed=%s, age=%d, friend=%d, health=%d)\n", S->heap.arr[1]->key, S->heap.arr[1]->name, S->heap.arr[1]->breed, S->heap.arr[1]->age, S->heap.arr[1]->friendliness, S->heap.arr[1]->health);
    }
}

/* Serves the highest-priority cat based on the active mode.
ADOPTION: adopt highest-priority non-quarantined cat.
TRIAGE: treat most urgent cat. */
void cmd_serve(Shelter *S)
{
    // check if the heap is empty
    if (S->heap.size == 0)
    {
        printf("No cats available.\n");
        return;
    }

    //possible vatiable
    Cat *servingCat = NULL;

    //When in Adoption mode, must store away the quarantine cats and then reconstruct
    if(S->mode == MODE_ADOPTION)
    {

        //Quarentine cats
        Cat **quarantineCatsArray = (Cat **)malloc(S->heap.size * sizeof(Cat*));
        int quarantineCnt = 0;

        //Keep extracting the first/root node untill a non-quarantine cat is found
        int size = S->heap.size;
        for(int i = 1; i <= size; i++)
        {
            //Assign the first node at the top
            Cat *topCat = S->heap.arr[1];

            //Bring the last one
            S->heap.arr[1] = S->heap.arr[S->heap.size];

            //Update size
            S->heap.size--;

            //Recalculate the heap
            if(S->heap.size > 0)
            {
                percolateDown(&S->heap, 1);
            }

            //Check if it's a quarantine cat
            if(topCat->quarantine == 1)
            {
                //Store it aside
                quarantineCatsArray[quarantineCnt] = topCat;
                quarantineCnt++;
            }
            //it's a non quarantine cat 
            else{
                servingCat = topCat;

                //One cat to be served per command
                break;
            }
        }

        //Display message
        if(servingCat == NULL)
        {
            printf("No adoptable cats available.\n");
        }
        else
        {
            printf("Serve now: %s (key=%.2f, name=%s, breed=%s, age=%d, friend=%d, health=%d)\n", servingCat->name, servingCat->key, servingCat->name, servingCat->breed, servingCat->age, servingCat->friendliness, servingCat->health);
        }

        
        //Reinsert and reconstruct the heap
        for(int i = 0; i < quarantineCnt; i++)
        {
            //insert
            insert(&S->heap, quarantineCatsArray[i]);
        }

        //free the quarantine array
        free(quarantineCatsArray);

    }

    //Else the active mode is triage
    else if (S->mode == MODE_TRIAGE)
    {
        //Simply serve the cat at the top
        servingCat = S->heap.arr[1];

        //Bring the last one
        S->heap.arr[1] = S->heap.arr[S->heap.size];

        //Update size
        S->heap.size--;

        //Recalculate the heap
        if(S->heap.size > 0)
        {
            percolateDown(&S->heap, 1);
        }

        //Display message
        printf("Serve now: %s (key=%.2f, name=%s, breed=%s, age=%d, friend=%d, health=%d)\n", servingCat->name, servingCat->key, servingCat->name, servingCat->breed, servingCat->age, servingCat->friendliness, servingCat->health);
    }

    //free the servingcat
    if(servingCat != NULL)
    {
        freeCat(servingCat);
    }
}

/* Sets S->mode, sets heap mode, then recompute_all_keys_and_build(S). */
void cmd_mode(Shelter *S, const char *mode_str)
{
    //Check current mode
    //if aoption
    if(strcmp(mode_str, "ADOPTION") == 0)
    {
        //Update mode
        S->mode = MODE_ADOPTION;
        S->heap.mode = MODE_ADOPTION;

        //Reconstruct
        recompute_all_keys_and_build(S);

        //Display
        printf("Mode set to %s. Rebuilding priorities...\n", mode_str);
    }
    //if triage
    else if(strcmp(mode_str, "TRIAGE") == 0)
    {
        //Update mode
        S->mode = MODE_TRIAGE;
        S->heap.mode = MODE_TRIAGE;

        //Reconstruct
        recompute_all_keys_and_build(S);

        //Display
        printf("Mode set to %s. Rebuilding priorities...\n", mode_str);
    }
    //all others
    else
    {
        //Display message
        printf("Unknown mode %s.\n", mode_str);
    }
}

/* Sets (or clears) featured breed and alpha, then
recompute_all_keys_and_build(S). */
void cmd_featured(Shelter *S, const char *breed, double alpha)
{
    //check if featured is cleared/reset
    if(strcmp(breed, "NONE") == 0)
    {
        //Free old data if exists
        if(S->featured_breed != NULL)
        {
            free(S->featured_breed);
        }

        S->featured_breed = NULL;
        S->alpha = 1.0;

        //Reconstruct
        recompute_all_keys_and_build(S);

        //Display
        printf("Featured breed cleared. Rebuilding priorities...\n");
    }
    else
    {
        //Free old data if exists
        if(S->featured_breed != NULL)
        {
            free(S->featured_breed);
        }

        //update feature
        int len = strlen(breed) + 1;
        S->featured_breed = (char*)malloc(len * sizeof(char)); //Allocate new space
        strcpy(S->featured_breed, breed);

        S->alpha = alpha;

        //Reconstruct
        recompute_all_keys_and_build(S);

        //Display
        printf("Featured breed set to %s with alpha=%.2f. Rebuilding priorities...\n", breed, alpha);
    }
}

/* Non-destructive: print top k according to active mode.
Recommended: copy heap array into a temp heap and extract k from the copy. */
void cmd_print(const Shelter *S, int k)
{
    // check if the heap is empty
    if (S->heap.size == 0)
    {
        printf("No cats available.\n");
        return;
    }

    //if it's here there's smth to print

    //print up to k lines (or fewer if fewer than k cats exist)
    int finalSize;

    //determine which one is the smaller value
    if(S->heap.size < k)
    {
        finalSize = S->heap.size;
    }
    else
    {
        finalSize = k;
    }

    //Create a temporary heap array
    CatHeap tempHearArray;
    tempHearArray.arr = (Cat **)malloc((S->heap.capacity + 1) * sizeof(Cat*));
    tempHearArray.size = S->heap.size;
    tempHearArray.capacity = S->heap.capacity;
    tempHearArray.mode = S->mode;

    //make a copy of the addresses of the original heap
    for(int i = 1; i <= S->heap.size; i++)
    {
        tempHearArray.arr[i] = S->heap.arr[i];
    }

    //Check for mode
    if(S->mode == MODE_ADOPTION)
    {
        for(int i = 1; i <= finalSize; i++)
        {
            //extract the top cat
            Cat *catTop = tempHearArray.arr[1];

            //bring the last one and replace it
            tempHearArray.arr[1] = tempHearArray.arr[tempHearArray.size];

            //update size
            tempHearArray.size--;

            //perlocate down
            if(tempHearArray.size > 0)
            {
                percolateDown(&tempHearArray, 1);
            }

            //Display message
            printf("[%d] %s (key=%.2f, ADOPTION)\n", i, catTop->name, catTop->key);
        }

        //free the temp array and not it's cats pointers since thath will affect the main heap
        free(tempHearArray.arr);
    }
    else if(S->mode == MODE_TRIAGE)
    {
        for(int i = 1; i <= finalSize; i++)
        {
            //extract the top cat
            Cat *catTop = tempHearArray.arr[1];

            //bring the last one and replace it
            tempHearArray.arr[1] = tempHearArray.arr[tempHearArray.size];

            //update size
            tempHearArray.size--;

            //perlocate down
            if(tempHearArray.size > 0)
            {
                percolateDown(&tempHearArray, 1);
            }

            //Display message
            printf("[%d] %s (key=%.2f, TRIAGE)\n", i, catTop->name, catTop->key);
        }

        //free the temp array and not it's cats pointers since thath will affect the main heap
        free(tempHearArray.arr);
    }
}

/*
=========================================================
Function definitions end
=========================================================
*/