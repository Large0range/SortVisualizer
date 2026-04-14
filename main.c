#include "raylib.h"
#include <stdlib.h>

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "style_cherry.h"

#include "sorting.h"

enum chosen_sort {ALGO_NONE, ALGO_BUBBLE, ALGO_SELECTION, ALGO_INSERTION, ALGO_H, ALGO_SHELL, ALGO_HEAP, ALGO_QUICK};
typedef enum chosen_sort Sort;

Sort draw_menu(int, int, int, int, unsigned int *);
Sort reset(SortingState *state, long long *highest, long long **numbers, unsigned int count, unsigned int high_num);

long long *generate_number_array(unsigned int size, unsigned int high_num, long long *highest);


int main()
{
   const int width = 800;
    const int height = 600;

    int w, h, i;
    long long highest;
    unsigned int count = width;
    long long *numbers = NULL;// = generate_number_array(count, height, &highest);

    unsigned int max_draw = height - 200;



    InitWindow(width, height, "Sorting Visualizations");
    SetExitKey(KEY_NULL);


    GuiLoadStyleCherry();
    bool showMessageBox = false;
    bool startup = true;


    SortingState state = create_sorting_state();
    Sort picked_algo = ALGO_NONE;

    int paddingX = 40;
    int paddingY = 20;

    int boxX = (width - (360 + paddingX * 2)) / 2;
    int boxY = (height - (360 + paddingY * 2)) / 2;


    const char *text = "Boh Mingle's Visual Sorting";
    int fontSize = 40;
    int textWidth = MeasureText(text, fontSize);
    int x = (width - textWidth) / 2;

    
    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_ESCAPE))
            picked_algo = reset(&state, &highest, &numbers, count, height);
        
        

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();
            ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));

            if (picked_algo == ALGO_NONE) {

    
                DrawText(text, x, 20, fontSize, GetColor(GuiGetStyle(DEFAULT, TEXT_COLOR_NORMAL)));



                picked_algo = draw_menu(paddingX, paddingY, boxX, boxY, &count);
                startup = true;
            } else if (!startup) {
                switch (picked_algo) {
                    case ALGO_BUBBLE:
                        state = bubble_sort_step(state, numbers, count);
                        break;
                    case ALGO_SELECTION:
                        state = selection_sort_step(state, numbers, count);
                        break;
                    case ALGO_INSERTION:
                        state = insertion_sort_step(state, numbers, count);
                        break;
                    case ALGO_H:
                        state = h_sort_step(state, numbers, count, 3);
                        break;
                    case ALGO_SHELL:
                        state = shell_sort_step(state, numbers, count);
                        break;
                    case ALGO_HEAP:
                        state = heap_sort_step(state, numbers, count);
                        break;
                    case ALGO_QUICK:
                        state = quick_sort_step(state, numbers, count);
                        break;
                    default:
                        printf("state %d?\n", picked_algo);
                        break;
                }

                for (i = 0; i < count; i++) {
                    h = (numbers[i] * max_draw) / highest;
                    if (state.iL == i && !state.finished)
                        DrawRectangle(i * w, height - h, w, h, GetColor(GuiGetStyle(DEFAULT,  BASE_COLOR_NORMAL)));
                    else if (state.jL == i && !state.finished)
                        DrawRectangle(i * w, height - h, w, h, GetColor(GuiGetStyle(DEFAULT,  BASE_COLOR_PRESSED)));
                    else
                        DrawRectangle(i * w, height - h, w, h, GetColor(GuiGetStyle(DEFAULT,  BASE_COLOR_FOCUSED)));
                }


                if (GuiButton((Rectangle){ 0, 0, 120, 30 }, GuiIconText(ICON_ARROW_LEFT, "Back"))) picked_algo = reset(&state, &highest, &numbers, count, height);
            } else {
                startup = false;
                numbers = generate_number_array(count, height, &highest);

                w = width / count;
                h = 30;//height / count;

                if (count <= 100)
                    SetTargetFPS(60);
                else
                    SetTargetFPS(0);
            }

        EndDrawing();
    }

    CloseWindow();


    free(numbers);
    return 0;
}

Sort draw_menu(int paddingX, int paddingY, int boxX, int boxY, unsigned int *count) {
    if (GuiButton((Rectangle){ boxX + 0, boxY + 0, 120, 30 }, "Bubble Sort")) return ALGO_BUBBLE;
    if (GuiButton((Rectangle){ boxX + 120 + paddingX, boxY + 0, 120, 30 }, "Selection Sort")) return ALGO_SELECTION;
    if (GuiButton((Rectangle){ boxX + 240 + paddingX * 2, boxY + 0, 120, 30 }, "Insertion Sort")) return ALGO_INSERTION;
    if (GuiButton((Rectangle){ boxX + 0, boxY + 30 + paddingY, 120, 30 }, "H Sort")) return ALGO_H;
    if (GuiButton((Rectangle){ boxX + 120 + paddingX, boxY + 30 + paddingY, 120, 30 }, "Shell Sort")) return ALGO_SHELL;
    if (GuiButton((Rectangle){ boxX + 240 + paddingX * 2, boxY + 30 + paddingY, 120, 30 }, "Heap Sort")) return ALGO_HEAP;
    if (GuiButton((Rectangle){ boxX + 120 + paddingX, boxY + 60 + paddingY * 2, 120, 30 }, "Quick Sort")) return ALGO_QUICK;


    if (GuiButton((Rectangle){ boxX + 0, boxY + 90 + paddingY * 10, 120, 30 }, "Count 10")) *count = 10;
    if (GuiButton((Rectangle){ boxX + 120 + paddingX, boxY + 90 + paddingY * 10, 120, 30 }, "Count 100")) *count = 100;
    if (GuiButton((Rectangle){ boxX + 240 + paddingX * 2, boxY + 90 + paddingY * 10, 120, 30 }, "Count Max")) *count = 800;


    return ALGO_NONE;
}

long long *generate_number_array(unsigned int size, unsigned int high_num, long long *highest) {
    long long *array = malloc(sizeof(long long) * size);

    long long h = 0;

    for (unsigned int i = 0; i < size; i++)  {
        array[i] = rand() % high_num;
        if (array[i] > h) h = array[i];
    }

    if (highest != NULL) *highest = h;

    return array;
}


Sort reset(SortingState *state, long long *highest, long long **numbers, unsigned int count, unsigned int high_num) {
    free(*numbers);
    *numbers = generate_number_array(count, high_num, highest);

    *state = create_sorting_state();
    
    return ALGO_NONE;
}


