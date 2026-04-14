#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <SDL2/SDL.h>


#include "sorting.h"

long long *generate_number_array(unsigned int size);

int main() {

    //int numbers[] = {5, 6, 1, 2, 4, 3, 9, 8, 7, 0};

    srand(time(0));
    int rect_count = 800;
    

    long long *numbers = generate_number_array(rect_count);
    //long long numbers[] = {7, 9, 4, 8, 2, 1, 1, 0, 1, 0 };

    SortingState sort_state = create_sorting_state();
    

    /*print_array(numbers, 10);
    printf("---------\n");
    quick_sort(numbers, 10);
    print_array(numbers, 10);
    */

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }

    int width = 800;
    int height = 600;

    SDL_Window *win = SDL_CreateWindow(
        "Sorting Visualization",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width, height,
        SDL_WINDOW_SHOWN
    );

    if (!win) {
        printf("Window Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
    SDL_Event e;


    int running = 1;
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = 0;
            }
        }

        //SORTING
        

        sort_state = quick_sort_step(sort_state, numbers, rect_count);



         // 🧼 Clear screen
        SDL_SetRenderDrawColor(renderer, 0,0,0,255); // white
        SDL_RenderClear(renderer);

        // 🟥 Define rectangle

        for (int i = 0; i < rect_count; i++) {
            SDL_Rect rect;
            rect.w = width / rect_count;
            rect.h = numbers[i];// * 50;

            rect.y = height - rect.h;
            rect.x = i * rect.w;

            // 🎨 Set color (red)
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            if (sort_state.iL == i)
                SDL_SetRenderDrawColor(renderer, 255, 0,0,255);
            if (sort_state.jL == i)
                SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);

            // 🔲 Fill rectangle
            SDL_RenderFillRect(renderer, &rect);
            //SDL_SetRenderDrawColor(renderer, 0,0,0, 255);

            // (optional) outline instead:
            SDL_RenderDrawRect(renderer, &rect);
        }

        // 📺 Present to screen
        SDL_RenderPresent(renderer);

        //SDL_Delay(100); // ~60 FPS
    }

    SDL_DestroyWindow(win);
    SDL_Quit();

    free(numbers);

    return 0;
}


long long *generate_number_array(unsigned int size) {
    long long *array = malloc(sizeof(long long) * size);

    for (unsigned int i = 0; i < size; i++)  {
        array[i] = rand() % size;
    }

    return array;
}


