#include "sorting.h"
#include "stack.h"

#include <time.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

//HELPER FUNCTIONS

SortingState create_sorting_state() {
    SortingState state;
    state.finished = 0;
    state.iL = 0;
    state.jL = 0;
    
    state.index_min = 0;
    state.h = 0;
    state.still_fixing = 0;
    state.fixing_index = 0;

    state.init = 1;

    return state;

}

void print_array(long long numbers[], unsigned int size) {
    for (int i = 0; i < size; i++) {
        printf("%lld ", numbers[i]);
    }
    printf("\n");
}

void swap(long long *a, long long *b) {
    long long tmp = *a;
    *a = *b;
    *b = tmp;
}

//BUBBLE SORT SECTION
SortingState create_bubble_state() {
    SortingState state;
    state.finished = 0;
    state.iL = 0;
    state.jL = 0;

    return state;
}

void bubble_sort(long long numbers[], unsigned int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1; j++) {
            if (numbers[j] > numbers[j+1]) swap(numbers + j, numbers + j + 1);
        }
    }
}

SortingState bubble_sort_step(SortingState state, long long numbers[], unsigned int size) {
    if (state.finished == 1) return state;

    if (state.jL >= size) {
        state.jL = 0;
        state.iL++;
        if (state.iL >= size) {
            state.finished = 1;
            return state;
        }

    }

    if (numbers[state.jL] > numbers[state.jL + 1]) swap(numbers + state.jL, numbers + state.jL + 1);
    state.jL++;

    return state;
}

//SELECTION SORT SECTION
SortingState create_selection_state() {
    SortingState state;

    state.finished = 0;
    state.iL = 0;
    state.jL = 0;
    state.index_min = 0;

    return state;
}

SortingState index_of_least_step(SortingState state, int *r, long long numbers[], unsigned int starting, unsigned int size) {
    if (state.finished) return state;

    if (state.jL >= size) {
        *r = state.index_min;

        state.jL = starting + 1;
        state.index_min = starting + 1;
        return state;
    }

    if (numbers[state.jL] < numbers[state.index_min]) state.index_min = state.jL;
    state.jL++;

    return state;
}

SortingState selection_sort_step(SortingState state, long long numbers[], unsigned int size) {
    if (state.finished) return state;

    if (state.iL == size) {
        state.finished = 1;
    }

    int r = -1;
    state = index_of_least_step(state, &r, numbers, state.iL, size);

    if (r != -1) {
        swap(numbers + state.iL, numbers + r);
        state.iL++;
    }

    return state;
}

int index_of_least(long long numbers[], unsigned int starting, unsigned int size) {
    int index_min = starting;

    for (int i = starting; i < size; i++) {
        if (numbers[i] < numbers[index_min]) {
            index_min = i;
        }
    }

    return index_min;
}

void selection_sort(long long numbers[], unsigned int size) {
    for (int i = 0; i < size-1; i++) {
        swap(numbers + i, numbers + index_of_least(numbers, i, size));
    }
}

//INSERTION SORT SECTION
SortingState create_insertion_sort_state() {
    SortingState state;

    state.finished = 0;
    state.iL = 1;
    state.jL = 0;

    state.index_min = 0;

    return state;
}

SortingState insertion_sort_step(SortingState state, long long numbers[], unsigned int size) { 
    if (state.finished) return state;
    
    if (state.iL >= size) {
        state.finished = 1;
        return state;
    }

    if (state.jL <= 0) {
        state.iL++;
        state.jL = state.iL;
        return state;
    }

    if (numbers[state.jL] < numbers[state.jL - 1]) {
        swap(numbers + state.jL, numbers + state.jL - 1);
    } else {
        state.jL = -1; // triggers the breaking condition in traditional insertion sort 
    }

    state.jL--;

    return state;
}

void insertion_sort(long long numbers[], unsigned int size) { 
    for (int i = 1; i < size; i++) {
        for (int j = i; j > 0; j--) {
            if (numbers[j] < numbers[j - 1]) {
                swap(numbers + j, numbers + j - 1);
            } else
                break;
        }
    }
}

//SHELL SORT SECTION
SortingState create_shell_sort_state() {
    SortingState state;
    state.finished = 0;
    state.iL = 0;
    state.jL = 0;
    state.index_min = 0;
    state.h = 0;

    return state;
}

SortingState h_sort_step(SortingState state, long long numbers[], unsigned int size, int h) { 
    if (state.finished) return state;
    
    if (state.iL >= size) {
        state.finished = 1;
        return state;
    }


    if (state.jL > h-1) {
        if (numbers[state.jL] < numbers[state.jL - h]) {
            swap(numbers + state.jL, numbers + state.jL - h);
        } else {
            state.jL = -1; // triggers the breaking condition in traditional insertion sort 
        }

        state.jL--;
    } else {
        state.iL++;
        state.jL = state.iL;
    }

    return state;
}

void h_sort(long long numbers[], unsigned int size, int h) {
    for (int i = 1; i < size; i++) {
        for (int j = i; j > h-1; j--) {
            if (numbers[j] < numbers[j - h]) {
                swap(numbers + j, numbers + j - h);
            } else
                break;
        }
    }
}

int gap_calc(int k) {
    return ceil(pow(9, k) - pow(4, k)) / (5 * pow(4, k-1));
}

int gap_count(unsigned int size) {
    int gap = 1;
    int k = 1;

    while (gap < size) {
        k++;
        gap = gap_calc(k);
    }
    
    return --k;
}

SortingState shell_sort_step(SortingState state, long long numbers[], unsigned int size) {
    if (state.index_min == 0) {
        state.index_min = gap_count(size);
        state.h = state.index_min;
    }
    
    if (state.h <= 0) state.finished = 1;

    if (state.finished) return state;

    state = h_sort_step(state, numbers, size, gap_calc(state.h));
    if (state.finished == 1) {
        state.finished = 0;
        state.h--;
        state.iL = 0;
        state.jL = 0;
    }

    return state;
}


void shell_sort(long long numbers[], unsigned int size) {
    int count = gap_count(size);

    for (int i = count; i > 0; i--) {
        h_sort(numbers, size, gap_calc(i));
    }
}

//HEAP SORT SECTION
SortingState fix_down_step(SortingState state, long long numbers[], unsigned int size, int index) {
    int lChild = index * 2 + 1;
    int rChild = index * 2 + 2;

    if (lChild >= size)  {
        state.still_fixing = 0;
        return state;
    } 

    int swappingIndex;
    if (rChild < size)    // if it has both children then check the highest
        swappingIndex = (numbers[lChild] > numbers[rChild]) ? lChild : rChild;  // assign the child we swap with to be of the highest priority
    else                    // otherwise only swap with the other child
        swappingIndex = lChild;

    if (numbers[index] < numbers[swappingIndex]) {      // if the parent of the child is of less priority then swap
        int tmp = numbers[index];
        numbers[index] = numbers[swappingIndex];
        numbers[swappingIndex] = tmp;

        //fix_down(numbers, size, swappingIndex);       // perform fix down for the next
        state.still_fixing = 1;
        state.fixing_index = swappingIndex;
        state.heap_size = size;
    } else {
        state.still_fixing = 0;
    }
    return state;
}

SortingState heap_sort_step(SortingState state, long long numbers[], unsigned int size) {
    if (state.finished) return state;

    if (state.still_fixing) {
        state = fix_down_step(state, numbers, state.heap_size, state.fixing_index);
        return state;
    }
    
    if (state.init) {
        state.iL = size/2 - 1;
        state.heap_size = size;
        state.init = 0;
    }

    if (state.iL >= 0) {
        state = fix_down_step(state, numbers, state.heap_size, state.iL);
        state.iL--;
        return state;
    } else {
        state.iL = size - 1;
    }

    //extraction

    if (state.heap_size > 0) {

        swap(numbers, numbers + state.heap_size - 1);
        state.heap_size--;

        state = fix_down_step(state, numbers, state.heap_size, 0);
    } else {
        state.finished = 1;
    }

    return state;
}


void fix_down(long long numbers[], unsigned int size, int index) {
    int lChild = index * 2 + 1;
    int rChild = index * 2 + 2;

    if (size-1 < lChild) return; // break out of recursion... no children

    int swappingIndex;
    if (rChild < size)    // if it has both children then check the highest
        swappingIndex = (numbers[lChild] > numbers[rChild]) ? lChild : rChild;  // assign the child we swap with to be of the highest priority
    else                    // otherwise only swap with the other child
        swappingIndex = lChild;

    if (numbers[index] < numbers[swappingIndex]) {      // if the parent of the child is of less priority then swap
        int tmp = numbers[index];
        numbers[index] = numbers[swappingIndex];
        numbers[swappingIndex] = tmp;

        fix_down(numbers, size, swappingIndex);       // perform fix down for the next
    }
}

void heap_sort(long long numbers[], unsigned int size) {
    for (int i = size/2 - 1; i >= 0; i--) {
        fix_down(numbers, size, i);
    }

    for (int end = size - 1; end > 0; end--) {
        // swap root with last
        swap(numbers, numbers + end);

        // fix heap (reduced size)
        fix_down(numbers, end, 0);
    }
}

//QUICK SORT SECTION
int min(int a, int b) {
    return (a < b) ? a : b;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

int pick_pivot(long long numbers[], int start, int end) {
    //pick middle of three random elements

    int a = numbers[(rand() % (end-start+1))+start];
    int b = numbers[(rand() % (end-start+1))+start];
    int c = numbers[(rand() % (end-start+1))+start];

    return a + b + c - min(a, min(b, c)) - max(a, max(b, c));

}
//SOLVE LATER IS BROKENH USE STACK.H IN ORDER TO CREATE THE RECURSION -- SUPORTS FUNCTION POINTERSh'

int pivot_index(long long numbers[], int start, int end) {
    return start;//rand() % (end-start) + start;
}

SortingState quick_sort_step(SortingState state, long long numbers[], unsigned int size) {
    //if (state.finished) return state;
    
    if (state.init) {
        srand(time(0));
        state.index_min = numbers[pivot_index(numbers, 0, size-1)];

        state.init = 0;
        state.jL = size-1;
        state.iL = 0;  // skip pivot

        state.start = 0;
        state.end = state.jL;

        state.quick_stack = NULL;
    }

    if (!is_empty(state.quick_stack) && state.finished) {
        STACK t = stack_pop(&state.quick_stack);
        
        state.start = get_start(t);
        state.end = get_end(t);
        state.iL = state.start;
        state.jL = state.end;

        state.index_min = numbers[pivot_index(numbers, state.start, state.end)];

        state.finished = 0;

        free(t);
    }

    //iL lscan jL rscan indexmin is pivot
    if (state.jL >= state.start && state.jL > state.iL && numbers[state.jL] >= state.index_min) {
        state.jL--;
        return state;
    } 

    if (state.iL <= state.end && state.iL < state.jL && numbers[state.iL] <= state.index_min) {
        state.iL++;
        return state;
    }


    
    swap(numbers + state.iL, numbers + state.jL);

    

    if (state.iL >= state.jL && !state.finished) {
        state.finished = 1;

        if (numbers[state.start] > numbers[state.iL])
            swap(numbers + state.start, numbers + state.iL);

        
        if (state.jL + 1 < state.end)
            stack_insert(&state.quick_stack, state.jL + 1, state.end);
        if (state.start < state.jL - 1)
            stack_insert(&state.quick_stack, state.start, state.jL - 1);
    }

    return state;
}


void quick_sort_partition(long long numbers[], int start, int end) {
    int pivot = pick_pivot(numbers, start, end); 

    int lscan = start;
    int rscan = end;

    while (lscan < rscan) {
        for (; rscan >= 0 && rscan > lscan && numbers[rscan] > pivot; rscan--) ; // find number that belongs on left of pivot

        if (rscan <= lscan) break;       // if one could not be found leave

        for (; lscan <= end && lscan < rscan && numbers[lscan] < pivot; lscan++) ;     // find number that belongs on right of pivot

        if (rscan > lscan) {     // make sure that this is a valid swap and we did not reach here because of scan finishes
            swap(numbers + lscan, numbers + rscan);
        }
    }


    if (start < lscan-1)
        quick_sort_partition(numbers, start, lscan-1);
    if (lscan+1 < end)
        quick_sort_partition(numbers, lscan+1, end);
}

void quick_sort(long long numbers[], unsigned int size) {
    srand(time(0));
    quick_sort_partition(numbers, 0, size-1);
}
