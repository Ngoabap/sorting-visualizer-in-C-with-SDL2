#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WINDOW_WIDTH 1100
#define WINDOW_HEIGHT 700
#define BENCHMARK_SIZE 30000
#define VISUAL_SIZE 160
#define MAX_VAL 500
#define POINT_SIZE 3

/* =========================================================================
   1. SORTING ALGORITHMS FOR 30,000 DATA POINTS (BENCHMARK)
   ========================================================================= */

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L);
    free(R);
}

void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

/* =========================================================================
   2. STATE STRUCTURES FOR SIMULTANEOUS STEP-BY-STEP VISUALIZATION
   ========================================================================= */

// State for Bubble Sort
typedef struct {
    int i, j;
    int activeA, activeB;
    int done;
} BubbleState;

// State for Insertion Sort
typedef struct {
    int i, j, key;
    int shifting;
    int activeA, activeB;
    int done;
} InsertionState;

// State for Iterative Bottom-Up Merge Sort (allows 1 step per frame)
typedef struct {
    int curr_size;
    int left_start;
    int merging;
    int i, j, k;
    int n1, n2;
    int left, mid, right;
    int L[VISUAL_SIZE];
    int R[VISUAL_SIZE];
    int activeA, activeB;
    int done;
} MergeState;

// State for Iterative Quick Sort using explicit stack (allows 1 step per frame)
typedef struct {
    int stack[VISUAL_SIZE * 2];
    int top;
    int partitioning;
    int low, high, pivot;
    int i, j;
    int activeA, activeB;
    int done;
} QuickState;

/* =========================================================================
   3. STEP-BY-STEP FUNCTIONS (1 COMPARISON / MOVE PER CALL)
   ========================================================================= */

void stepBubble(int arr[], int n, BubbleState *s) {
    if (s->done) { s->activeA = s->activeB = -1; return; }
    if (s->i < n - 1) {
        if (s->j < n - s->i - 1) {
            s->activeA = s->j;
            s->activeB = s->j + 1;
            if (arr[s->j] > arr[s->j + 1]) {
                int tmp = arr[s->j];
                arr[s->j] = arr[s->j + 1];
                arr[s->j + 1] = tmp;
            }
            s->j++;
        } else {
            s->j = 0;
            s->i++;
        }
    } else {
        s->done = 1;
        s->activeA = s->activeB = -1;
    }
}

void stepInsertion(int arr[], int n, InsertionState *s) {
    if (s->done) { s->activeA = s->activeB = -1; return; }
    if (s->i < n) {
        if (!s->shifting) {
            s->key = arr[s->i];
            s->j = s->i - 1;
            s->shifting = 1;
        }
        if (s->j >= 0 && arr[s->j] > s->key) {
            arr[s->j + 1] = arr[s->j];
            s->activeA = s->j;
            s->activeB = s->j + 1;
            s->j--;
        } else {
            arr[s->j + 1] = s->key;
            s->activeA = s->j + 1;
            s->activeB = s->i;
            s->i++;
            s->shifting = 0;
        }
    } else {
        s->done = 1;
        s->activeA = s->activeB = -1;
    }
}

void stepMerge(int arr[], int n, MergeState *s) {
    if (s->done) { s->activeA = s->activeB = -1; return; }
    if (!s->merging) {
        if (s->curr_size >= n) {
            s->done = 1;
            s->activeA = s->activeB = -1;
            return;
        }
        if (s->left_start >= n - 1) {
            s->curr_size *= 2;
            s->left_start = 0;
            return;
        }
        s->left = s->left_start;
        s->mid = s->left + s->curr_size - 1;
        if (s->mid >= n - 1) {
            s->left_start += 2 * s->curr_size;
            return;
        }
        s->right = (s->left + 2 * s->curr_size - 1 < n - 1) ? (s->left + 2 * s->curr_size - 1) : (n - 1);
        s->n1 = s->mid - s->left + 1;
        s->n2 = s->right - s->mid;
        for (int a = 0; a < s->n1; a++) s->L[a] = arr[s->left + a];
        for (int b = 0; b < s->n2; b++) s->R[b] = arr[s->mid + 1 + b];
        s->i = 0;
        s->j = 0;
        s->k = s->left;
        s->merging = 1;
    }

    if (s->i < s->n1 && s->j < s->n2) {
        if (s->L[s->i] <= s->R[s->j]) arr[s->k] = s->L[s->i++];
        else arr[s->k] = s->R[s->j++];
        s->activeA = s->k;
        s->activeB = s->mid;
        s->k++;
    } else if (s->i < s->n1) {
        arr[s->k] = s->L[s->i++];
        s->activeA = s->k;
        s->activeB = -1;
        s->k++;
    } else if (s->j < s->n2) {
        arr[s->k] = s->R[s->j++];
        s->activeA = s->k;
        s->activeB = -1;
        s->k++;
    } else {
        s->merging = 0;
        s->left_start += 2 * s->curr_size;
    }
}

void stepQuick(int arr[], QuickState *s) {
    if (s->done) { s->activeA = s->activeB = -1; return; }
    if (!s->partitioning) {
        if (s->top < 0) {
            s->done = 1;
            s->activeA = s->activeB = -1;
            return;
        }
        s->high = s->stack[s->top--];
        s->low = s->stack[s->top--];
        s->pivot = arr[s->high];
        s->i = s->low - 1;
        s->j = s->low;
        s->partitioning = 1;
    }

    if (s->j <= s->high - 1) {
        s->activeA = s->j;
        s->activeB = s->high;
        if (arr[s->j] < s->pivot) {
            s->i++;
            int tmp = arr[s->i];
            arr[s->i] = arr[s->j];
            arr[s->j] = tmp;
        }
        s->j++;
    } else {
        int pi = s->i + 1;
        int tmp = arr[pi];
        arr[pi] = arr[s->high];
        arr[s->high] = tmp;
        s->activeA = pi;
        s->activeB = s->high;

        if (pi - 1 > s->low) {
            s->stack[++s->top] = s->low;
            s->stack[++s->top] = pi - 1;
        }
        if (pi + 1 < s->high) {
            s->stack[++s->top] = pi + 1;
            s->stack[++s->top] = s->high;
        }
        s->partitioning = 0;
    }
}

/* =========================================================================
   4. GRAPHICS RENDERING (2x2 GRID & BENCHMARK CHART)
   ========================================================================= */

void renderText(SDL_Renderer *renderer, TTF_Font *font, const char *text, int x, int y, SDL_Color color, int centered) {
    if (!font) return;
    SDL_Surface *surf = TTF_RenderUTF8_Blended(font, text, color);
    if (!surf) return;

    SDL_Texture *tex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_Rect dst = { centered ? (x - surf->w / 2) : x, y, surf->w, surf->h };
    SDL_RenderCopy(renderer, tex, NULL, &dst);

    SDL_DestroyTexture(tex);
    SDL_FreeSurface(surf);
}

// Draws one quadrant box with densely packed data points
void drawQuadrant(SDL_Renderer *renderer, TTF_Font *font, SDL_Rect box, int arr[], int n,
                  int activeA, int activeB, const char *title, SDL_Color dotColor, int isDone) {
    // 1. Box background & border
    SDL_SetRenderDrawColor(renderer, 25, 30, 42, 255);
    SDL_RenderFillRect(renderer, &box);
    SDL_SetRenderDrawColor(renderer, isDone ? 80 : 60, isDone ? 200 : 70, isDone ? 120 : 95, 255);
    SDL_RenderDrawRect(renderer, &box);

    // 2. Legend at top-left of the box
    SDL_Color textColor = isDone ? (SDL_Color){120, 240, 150, 255} : (SDL_Color){240, 240, 245, 255};
    renderText(renderer, font, title, box.x + 12, box.y + 8, textColor, 0);

    // 3. Compact data area inside the box (no excessive spacing)
    int padX = 12;
    int topMargin = 38;
    int bottomMargin = 10;
    int plotW = box.w - 2 * padX;
    int plotH = box.h - topMargin - bottomMargin;

    // Calculate point width so points touch/pack tightly without wide gaps
    int pointW = plotW / n;
    if (pointW < POINT_SIZE) pointW = POINT_SIZE;

    for (int i = 0; i < n; i++) {
        // Exact proportional X mapping across plotW so there are no empty gaps
        int px = box.x + padX + (i * (plotW - pointW)) / (n - 1);
        int py = (box.y + box.h - bottomMargin - pointW) - ((arr[i] * (plotH - pointW)) / MAX_VAL);

        if (i == activeA || i == activeB) {
            SDL_SetRenderDrawColor(renderer, 255, 70, 70, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, dotColor.r, dotColor.g, dotColor.b, 255);
        }

        SDL_Rect pt = { px, py, pointW, pointW };
        SDL_RenderFillRect(renderer, &pt);
    }
}

void drawBenchmarkChart(SDL_Renderer *renderer, double times[4], TTF_Font *font) {
    SDL_SetRenderDrawColor(renderer, 20, 24, 34, 255);
    SDL_RenderClear(renderer);

    double maxTime = times[0];
    for (int i = 1; i < 4; i++) {
        if (times[i] > maxTime) maxTime = times[i];
    }
    if (maxTime <= 0.0) maxTime = 0.001;

    SDL_Color colors[4] = {
        {235, 77, 75, 255},
        {240, 147, 43, 255},
        {106, 176, 76, 255},
        {34, 166, 179, 255},
    };

    const char *algoNames[4] = { "Bubble Sort", "Insertion Sort", "Merge Sort", "Quick Sort" };
    SDL_Color white = {240, 240, 245, 255};
    SDL_Color gray  = {170, 175, 190, 255};

    renderText(renderer, font, "Benchmark: 30,000 Elements | Press [SPACE] for 4-in-1 Simultaneous Race", WINDOW_WIDTH / 2, 20, white, 1);

    int barWidth = 110;
    int spacing = 110;
    int startX = 165;
    int maxBarHeight = WINDOW_HEIGHT - 180;
    int baseLineY = WINDOW_HEIGHT - 70;

    SDL_SetRenderDrawColor(renderer, 180, 180, 190, 255);
    SDL_RenderDrawLine(renderer, 100, baseLineY, WINDOW_WIDTH - 100, baseLineY);

    char timeBuffer[32];
    for (int i = 0; i < 4; i++) {
        int barHeight = (int)((times[i] / maxTime) * maxBarHeight);
        if (barHeight < 6) barHeight = 6;

        int barX = startX + i * (barWidth + spacing);
        int barY = baseLineY - barHeight;
        int centerX = barX + (barWidth / 2);

        SDL_SetRenderDrawColor(renderer, colors[i].r, colors[i].g, colors[i].b, 255);
        SDL_Rect rect = { barX, barY, barWidth, barHeight };
        SDL_RenderFillRect(renderer, &rect);

        snprintf(timeBuffer, sizeof(timeBuffer), "%.4f s", times[i]);
        renderText(renderer, font, timeBuffer, centerX, barY - 28, white, 1);
        renderText(renderer, font, algoNames[i], centerX, baseLineY + 14, gray, 1);
    }

    SDL_RenderPresent(renderer);
}

/* =========================================================================
   5. MAIN PROGRAM
   ========================================================================= */

void copyArray(int src[], int dst[], int n) {
    memcpy(dst, src, n * sizeof(int));
}

void generateRandom(int arr[], int n, int maxVal) {
    for (int i = 0; i < n; i++) arr[i] = (rand() % maxVal) + 1;
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    srand((unsigned int)time(NULL));

    /* --- STEP A: Benchmark on 30,000 elements --- */
    int *baseData = (int *)malloc(BENCHMARK_SIZE * sizeof(int));
    int *workData = (int *)malloc(BENCHMARK_SIZE * sizeof(int));
    generateRandom(baseData, BENCHMARK_SIZE, 100000);

    double times[4];
    clock_t start, end;

    printf("Benchmarking sorting performance on %d random elements...\n\n", BENCHMARK_SIZE);

    copyArray(baseData, workData, BENCHMARK_SIZE);
    start = clock(); bubbleSort(workData, BENCHMARK_SIZE); end = clock();
    times[0] = (double)(end - start) / CLOCKS_PER_SEC;

    copyArray(baseData, workData, BENCHMARK_SIZE);
    start = clock(); insertionSort(workData, BENCHMARK_SIZE); end = clock();
    times[1] = (double)(end - start) / CLOCKS_PER_SEC;

    copyArray(baseData, workData, BENCHMARK_SIZE);
    start = clock(); mergeSort(workData, 0, BENCHMARK_SIZE - 1); end = clock();
    times[2] = (double)(end - start) / CLOCKS_PER_SEC;

    copyArray(baseData, workData, BENCHMARK_SIZE);
    start = clock(); quickSort(workData, 0, BENCHMARK_SIZE - 1); end = clock();
    times[3] = (double)(end - start) / CLOCKS_PER_SEC;

    printf("+-------------------+-----------------+-----------------+\n");
    printf("| Algorithm         | Complexity      | Time (30,000)   |\n");
    printf("+-------------------+-----------------+-----------------+\n");
    printf("| 1. Bubble Sort    | O(n^2)          | %8.4f s      |\n", times[0]);
    printf("| 2. Insertion Sort | O(n^2)          | %8.4f s      |\n", times[1]);
    printf("| 3. Merge Sort     | O(n log n)      | %8.4f s      |\n", times[2]);
    printf("| 4. Quick Sort     | O(n log n)      | %8.4f s      |\n", times[3]);
    printf("+-------------------+-----------------+-----------------+\n");

    free(baseData);
    free(workData);

    /* --- STEP B: SDL2 Initialization --- */
    if (SDL_Init(SDL_INIT_VIDEO) < 0) return 1;
    if (TTF_Init() < 0) { SDL_Quit(); return 1; }

    TTF_Font *font = TTF_OpenFont("arial.ttf", 17);
    if (!font) font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 17);

    SDL_Window *window = SDL_CreateWindow(
        "4-in-1 Simultaneous Sorting Visualizer",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN
    );
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // 0 = Benchmark chart, 1 = Simultaneous 4-Box Race
    int mode = 0;
    int running = 1;
    SDL_Event event;

    // Arrays & States for the 4 boxes
    int visBase[VISUAL_SIZE];
    int arrBubble[VISUAL_SIZE], arrInsert[VISUAL_SIZE], arrMerge[VISUAL_SIZE], arrQuick[VISUAL_SIZE];
    BubbleState stBubble;
    InsertionState stInsert;
    MergeState stMerge;
    QuickState stQuick;

    // Define the 4 compact boxes (2x2 Grid with 10px padding)
    int pad = 10;
    int boxW = (WINDOW_WIDTH - 3 * pad) / 2;
    int boxH = (WINDOW_HEIGHT - 3 * pad) / 2;
    SDL_Rect boxes[4] = {
        { pad,            pad,            boxW, boxH }, // Top-Left: Bubble
        { 2 * pad + boxW, pad,            boxW, boxH }, // Top-Right: Insertion
        { pad,            2 * pad + boxH, boxW, boxH }, // Bottom-Left: Merge
        { 2 * pad + boxW, 2 * pad + boxH, boxW, boxH }  // Bottom-Right: Quick
    };

    SDL_Color dotColors[4] = {
        {235, 95, 95, 255},   // Red-ish
        {245, 165, 65, 255},  // Orange
        {115, 205, 95, 255},  // Green
        {75, 195, 235, 255}   // Cyan
    };

    drawBenchmarkChart(renderer, times, font);

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = 0;
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_ESCAPE) running = 0;
                if (event.key.keysym.sym == SDLK_SPACE) {
                    // Initialize / Reset all 4 arrays with the exact same random dataset
                    generateRandom(visBase, VISUAL_SIZE, MAX_VAL);
                    copyArray(visBase, arrBubble, VISUAL_SIZE);
                    copyArray(visBase, arrInsert, VISUAL_SIZE);
                    copyArray(visBase, arrMerge, VISUAL_SIZE);
                    copyArray(visBase, arrQuick, VISUAL_SIZE);

                    memset(&stBubble, 0, sizeof(BubbleState));
                    memset(&stInsert, 0, sizeof(InsertionState));
                    memset(&stMerge,  0, sizeof(MergeState));
                    stMerge.curr_size = 1;

                    memset(&stQuick, 0, sizeof(QuickState));
                    stQuick.top = -1;
                    stQuick.stack[++stQuick.top] = 0;
                    stQuick.stack[++stQuick.top] = VISUAL_SIZE - 1;

                    mode = 1;
                }
                if (event.key.keysym.sym == SDLK_b) {
                    mode = 0;
                    drawBenchmarkChart(renderer, times, font);
                }
            }
        }

        if (mode == 1) {
            // Advance all 4 sorting algorithms simultaneously (4 steps per frame for smooth speed)
            for (int step = 0; step < 4; step++) {
                stepBubble(arrBubble, VISUAL_SIZE, &stBubble);
                stepInsertion(arrInsert, VISUAL_SIZE, &stInsert);
                stepMerge(arrMerge, VISUAL_SIZE, &stMerge);
                stepQuick(arrQuick, &stQuick);
            }

            // Clear main background
            SDL_SetRenderDrawColor(renderer, 14, 17, 24, 255);
            SDL_RenderClear(renderer);

            // Render all 4 boxes at the exact same time
            drawQuadrant(renderer, font, boxes[0], arrBubble, VISUAL_SIZE, stBubble.activeA, stBubble.activeB,
                         stBubble.done ? "1. Bubble Sort - DONE" : "1. Bubble Sort - O(n^2)", dotColors[0], stBubble.done);

            drawQuadrant(renderer, font, boxes[1], arrInsert, VISUAL_SIZE, stInsert.activeA, stInsert.activeB,
                         stInsert.done ? "2. Insertion Sort - DONE" : "2. Insertion Sort - O(n^2)", dotColors[1], stInsert.done);

            drawQuadrant(renderer, font, boxes[2], arrMerge, VISUAL_SIZE, stMerge.activeA, stMerge.activeB,
                         stMerge.done ? "3. Merge Sort - DONE" : "3. Merge Sort - O(n log n)", dotColors[2], stMerge.done);

            drawQuadrant(renderer, font, boxes[3], arrQuick, VISUAL_SIZE, stQuick.activeA, stQuick.activeB,
                         stQuick.done ? "4. Quick Sort - DONE" : "4. Quick Sort - O(n log n)", dotColors[3], stQuick.done);

            SDL_RenderPresent(renderer);
            SDL_Delay(16); // ~60 FPS
        } else {
            SDL_Delay(30);
        }
    }

    if (font) TTF_CloseFont(font);
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
