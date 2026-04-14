#ifndef SORTING_H
#define SORTING_H



//visual sorting structures
struct sorting_state {
    int finished;
    int iL;
    int jL;

    int index_min;
    int h;

    int still_fixing;
    int fixing_index;
    int heap_size;
    int init;

    void * quick_stack;
    int start;
    int end;
};




typedef struct sorting_state SortingState;

SortingState create_sorting_state();


SortingState create_bubble_state();
SortingState create_selection_state();
SortingState create_insertion_sort_state();
SortingState create_shell_sort_state();



//visual sorting
SortingState bubble_sort_step(SortingState state, long long numbers[], unsigned int size);
SortingState selection_sort_step(SortingState state, long long numbers[], unsigned int size);
SortingState insertion_sort_step(SortingState state, long long numbers[], unsigned int size);
SortingState h_sort_step(SortingState state, long long numbers[], unsigned int size, int h);
SortingState shell_sort_step(SortingState state, long long numbers[], unsigned int size);
SortingState heap_sort_step(SortingState state, long long numbers[], unsigned int size);
SortingState quick_sort_step(SortingState state, long long numbers[], unsigned int size);

//real sorting
void h_sort(long long numbers[], unsigned int size, int h);

void bubble_sort(long long numbers[], unsigned int size);
void selection_sort(long long numbers[], unsigned int size);
void insertion_sort(long long numbers[], unsigned int size);
void shell_sort(long long numbers[], unsigned int size);
void heap_sort(long long numbers[], unsigned int size);
void quick_sort(long long numbers[], unsigned int size);


//helper functions
void print_array(long long numbers[], unsigned int size);

void swap(long long *a, long long *b);

#endif